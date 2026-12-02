use anyhow::{Context, Result};
use serde::{Deserialize, Serialize};
use std::collections::{BTreeMap, HashMap, HashSet};
use std::fs;
use std::hash::{Hash, Hasher};
use std::path::{Path, PathBuf};
use std::thread;
use std::time::{Duration, Instant};

use crate::parse::{
    HackDetailRecord, HackIndexRow, ProblemIndexRow, ProblemRecord, now_iso, parse_active_last_page,
    parse_feed_rows, parse_problems_page,
};
use crate::task::{
    CheckerKind, ProgramSource, ReferenceHack, ResourceLimits, TaskSpec, infer_bug_class,
};
use crate::uoj::UojClient;

pub fn atomic_write_json<T: Serialize>(path: &Path, val: &T) -> Result<()> {
    if let Some(p) = path.parent() {
        fs::create_dir_all(p)?;
    }
    let tmp = path.with_extension("json.tmp");
    fs::write(&tmp, serde_json::to_string_pretty(val)?)?;
    fs::rename(&tmp, path)?;
    Ok(())
}

pub fn atomic_write_jsonl<T: Serialize>(path: &Path, rows: &[T]) -> Result<()> {
    if let Some(p) = path.parent() {
        fs::create_dir_all(p)?;
    }
    let tmp = path.with_extension("jsonl.tmp");
    let mut buf = String::with_capacity(rows.len() * 256);
    for r in rows {
        buf.push_str(&serde_json::to_string(r)?);
        buf.push('\n');
    }
    fs::write(&tmp, buf)?;
    fs::rename(&tmp, path)?;
    Ok(())
}

pub fn read_jsonl<T: for<'de> Deserialize<'de>>(path: &Path) -> Result<Vec<T>> {
    if !path.exists() {
        return Ok(Vec::new());
    }
    let txt = fs::read_to_string(path)?;
    let mut out = Vec::new();
    for line in txt.lines() {
        let s = line.trim();
        if !s.is_empty() {
            out.push(serde_json::from_str(s)?);
        }
    }
    Ok(out)
}

fn dataset_dir(root: &Path) -> PathBuf {
    root.join("dataset")
}

fn get_last_page(c: &mut UojClient, path: &str, extra: &[(&str, String)]) -> Result<u32> {
    let mut q = extra.to_vec();
    q.push(("page", "999999".to_string()));
    let (_, _, body) = c.get_raw(path, &q, true)?;
    Ok(parse_active_last_page(&body))
}

pub fn stage_problems_index(c: &mut UojClient, delay: Duration) -> Result<Vec<ProblemIndexRow>> {
    let ddir = dataset_dir(c.root());
    let out_path = ddir.join("problems_index.jsonl");
    let last_page = get_last_page(c, "/problems", &[])?;
    println!("[problems_index] {} pages to fetch...", last_page);

    let mut all_rows = Vec::new();
    let mut seen = HashSet::new();
    for page in 1..=last_page {
        let (_, _, body) = c.get_raw("/problems", &[("page", page.to_string())], true)?;
        let rows = parse_problems_page(&body);
        for row in rows {
            if seen.insert(row.id) {
                all_rows.push(row);
            }
        }
        println!("  page {}/{}: total {}", page, last_page, all_rows.len());
        if page < last_page {
            thread::sleep(delay);
        }
    }
    all_rows.sort_by_key(|r| r.id);
    atomic_write_jsonl(&out_path, &all_rows)?;
    println!(
        "[problems_index] saved {} problems -> {}",
        all_rows.len(),
        out_path.display()
    );
    Ok(all_rows)
}

pub fn stage_problems(c: &mut UojClient, delay: Duration, limit: usize) -> Result<()> {
    let ddir = dataset_dir(c.root());
    let idx_path = ddir.join("problems_index.jsonl");
    let rows = if idx_path.exists() {
        read_jsonl::<ProblemIndexRow>(&idx_path)?
    } else {
        stage_problems_index(c, delay)?
    };

    let pdir = ddir.join("problems");
    fs::create_dir_all(&pdir)?;

    let all_todo: Vec<u64> = rows
        .iter()
        .map(|r| r.id)
        .filter(|pid| !pdir.join(format!("{}.json", pid)).exists())
        .collect();
    let already = rows.len() - all_todo.len();
    let todo: Vec<u64> = if limit > 0 {
        all_todo.into_iter().take(limit).collect()
    } else {
        all_todo
    };
    println!(
        "[problems] total={}, already_cached={}, to_fetch={}",
        rows.len(),
        already,
        todo.len()
    );

    let t0 = Instant::now();
    let mut fetched = 0usize;
    let mut errors = 0usize;
    for (idx, pid) in todo.iter().enumerate() {
        let i = idx + 1;
        match c.fetch_problem(*pid) {
            Ok(rec) => {
                if rec.error.is_some() {
                    errors += 1;
                }
                atomic_write_json(&pdir.join(format!("{}.json", pid)), &rec)?;
                fetched += 1;
            }
            Err(e) => {
                errors += 1;
                eprintln!("  [WARN] problem #{}: {}", pid, e);
            }
        }
        if i % 50 == 0 || i == todo.len() {
            let dt = t0.elapsed().as_secs_f64().max(1e-6);
            let rate = i as f64 / dt;
            let eta_m = ((todo.len() - i) as f64 / rate.max(1e-6)) / 60.0;
            println!(
                "  [problems] {}/{} ({:.2}/s, ETA {:.1}m, errs={})",
                i,
                todo.len(),
                rate,
                eta_m,
                errors
            );
        }
        if i < todo.len() {
            thread::sleep(delay);
        }
    }
    println!("[problems] done: fetched={}, errors={}", fetched, errors);
    Ok(())
}

#[derive(Debug, Serialize, Deserialize)]
struct FeedCkpt {
    last_page: u32,
    next_page: u32,
    count: usize,
}

pub fn stage_hacks_index(
    c: &mut UojClient,
    status: Option<u8>,
    delay: Duration,
) -> Result<Vec<HackIndexRow>> {
    let ddir = dataset_dir(c.root());
    let (fname, tag) = match status {
        Some(1) => ("hacks_success_index.jsonl", "hacks_status=1"),
        Some(2) => ("hacks_fail_index.jsonl", "hacks_status=2"),
        _ => ("hacks_all_index.jsonl", "hacks_all"),
    };
    let out_path = ddir.join(fname);
    let ckpt_path = out_path.with_extension("ckpt.json");

    let mut extra = Vec::new();
    if let Some(s) = status {
        extra.push(("status", s.to_string()));
    }
    let last_page = get_last_page(c, "/hacks", &extra)?;

    let mut rows_all: Vec<HackIndexRow> = read_jsonl(&out_path)?;
    let mut seen: HashSet<u64> = rows_all.iter().map(|r| r.hack_id).collect();
    let mut start_page = 1u32;
    if ckpt_path.exists() {
        if let Ok(txt) = fs::read_to_string(&ckpt_path) {
            if let Ok(ck) = serde_json::from_str::<FeedCkpt>(&txt) {
                if ck.last_page == last_page && ck.next_page <= last_page + 1 {
                    start_page = ck.next_page;
                }
            }
        }
    }
    if start_page > last_page && !rows_all.is_empty() {
        println!(
            "[{}] already complete ({} rows across {} pages)",
            tag,
            rows_all.len(),
            last_page
        );
        return Ok(rows_all);
    }

    println!(
        "[{}] pages {}..{} (existing={})...",
        tag,
        start_page,
        last_page,
        rows_all.len()
    );
    let t0 = Instant::now();
    let total_n = (last_page - start_page + 1) as f64;
    for page in start_page..=last_page {
        let mut q = extra.clone();
        q.push(("page", page.to_string()));
        let (_, _, body) = c.get_raw("/hacks", &q, true)?;
        let rows = parse_feed_rows(&body);
        for row in rows {
            if seen.insert(row.hack_id) {
                rows_all.push(row);
            }
        }
        let done_n = (page - start_page + 1) as f64;
        if page % 25 == 0 || page == last_page {
            atomic_write_jsonl(&out_path, &rows_all)?;
            atomic_write_json(
                &ckpt_path,
                &FeedCkpt {
                    last_page,
                    next_page: page + 1,
                    count: rows_all.len(),
                },
            )?;
            let dt = t0.elapsed().as_secs_f64().max(1e-6);
            let rate = done_n / dt;
            let eta_m = ((total_n - done_n) / rate.max(1e-6)) / 60.0;
            println!(
                "  [{}] page {}/{} | rows={} ({:.2} pg/s, ETA {:.1}m)",
                tag,
                page,
                last_page,
                rows_all.len(),
                rate,
                eta_m
            );
        }
        if page < last_page {
            thread::sleep(delay);
        }
    }

    rows_all.sort_by(|a, b| b.hack_id.cmp(&a.hack_id));
    atomic_write_jsonl(&out_path, &rows_all)?;
    atomic_write_json(
        &ckpt_path,
        &FeedCkpt {
            last_page,
            next_page: last_page + 1,
            count: rows_all.len(),
        },
    )?;
    println!(
        "[{}] saved {} rows -> {}",
        tag,
        rows_all.len(),
        out_path.display()
    );
    Ok(rows_all)
}

pub fn stage_hacks_success_details(
    c: &mut UojClient,
    delay: Duration,
    limit: usize,
) -> Result<()> {
    c.ensure_logged_in()?;
    let ddir = dataset_dir(c.root());
    let idx_path = ddir.join("hacks_success_index.jsonl");
    let rows = if idx_path.exists() {
        read_jsonl::<HackIndexRow>(&idx_path)?
    } else {
        stage_hacks_index(c, Some(1), delay)?
    };

    let hdir = ddir.join("hacks_success");
    fs::create_dir_all(&hdir)?;

    let all_todo: Vec<u64> = rows
        .iter()
        .map(|r| r.hack_id)
        .filter(|hid| !hdir.join(format!("{}.json", hid)).exists())
        .collect();
    let already = rows.len() - all_todo.len();
    let todo: Vec<u64> = if limit > 0 {
        all_todo.into_iter().take(limit).collect()
    } else {
        all_todo
    };
    println!(
        "[hacks_success] total={}, already_cached={}, to_fetch={}",
        rows.len(),
        already,
        todo.len()
    );

    let t0 = Instant::now();
    let mut fetched = 0usize;
    let mut errors = 0usize;
    let mut no_src = 0usize;
    for (idx, hid) in todo.iter().enumerate() {
        let i = idx + 1;
        match c.fetch_hack(*hid) {
            Ok(rec) => {
                if rec.error.is_some() {
                    errors += 1;
                } else if rec.submission.source.is_none() {
                    no_src += 1;
                }
                atomic_write_json(&hdir.join(format!("{}.json", hid)), &rec)?;
                fetched += 1;
            }
            Err(e) => {
                errors += 1;
                eprintln!("  [WARN] hack #{}: {}", hid, e);
            }
        }
        if i % 50 == 0 || i == todo.len() {
            let dt = t0.elapsed().as_secs_f64().max(1e-6);
            let rate = i as f64 / dt;
            let eta_m = ((todo.len() - i) as f64 / rate.max(1e-6)) / 60.0;
            println!(
                "  [hacks_success] {}/{} ({:.2}/s, ETA {:.1}m, errs={}, no_src={})",
                i,
                todo.len(),
                rate,
                eta_m,
                errors,
                no_src
            );
        }
        if i < todo.len() {
            thread::sleep(delay);
        }
    }
    println!(
        "[hacks_success] done: fetched={}, errors={}, no_src={}",
        fetched, errors, no_src
    );
    Ok(())
}

#[derive(Debug, Serialize, Deserialize)]
pub struct MergedHackRecord {
    pub hack_id: u64,
    pub problem_id: u64,
    pub problem_title: String,
    pub problem_type: String,
    pub time_limit: Option<String>,
    pub memory_limit: Option<String>,
    pub statement_md: String,
    pub samples: Vec<crate::parse::SamplePair>,
    pub submission_id: Option<u64>,
    pub language: Option<String>,
    pub weak_source: String,
    pub verdict: String,
    pub bug_class: crate::task::BugClass,
    pub extra_time_ms: Option<serde_json::Value>,
    pub extra_memory_kb: Option<serde_json::Value>,
    pub hack_input: Option<String>,
    pub hack_input_truncated: bool,
    pub weak_output: Option<String>,
    pub checker_result: Option<String>,
    pub hacker: Option<String>,
    pub owner: Option<String>,
    pub submit_time: Option<String>,
}

fn hash_str(s: &str) -> u64 {
    let mut h = std::collections::hash_map::DefaultHasher::new();
    s.hash(&mut h);
    h.finish()
}

pub fn stage_merge_and_analyze(root: &Path) -> Result<serde_json::Value> {
    let ddir = dataset_dir(root);
    let pdir = ddir.join("problems");
    let hdir = ddir.join("hacks_success");
    let p_idx: Vec<ProblemIndexRow> = read_jsonl(&ddir.join("problems_index.jsonl"))?;
    let hs_idx: Vec<HackIndexRow> = read_jsonl(&ddir.join("hacks_success_index.jsonl"))?;
    let ha_idx: Vec<HackIndexRow> = read_jsonl(&ddir.join("hacks_all_index.jsonl"))?;

    let mut problems: HashMap<u64, ProblemRecord> = HashMap::new();
    if pdir.exists() {
        for ent in fs::read_dir(&pdir)? {
            let p = ent?.path();
            if p.extension().and_then(|s| s.to_str()) != Some("json") {
                continue;
            }
            let obj: ProblemRecord = serde_json::from_str(&fs::read_to_string(&p)?)
                .with_context(|| format!("parsing {}", p.display()))?;
            if obj.error.is_none() {
                problems.insert(obj.id, obj);
            }
        }
    }

    let mut hacks: Vec<HackDetailRecord> = Vec::new();
    if hdir.exists() {
        for ent in fs::read_dir(&hdir)? {
            let p = ent?.path();
            if p.extension().and_then(|s| s.to_str()) != Some("json") {
                continue;
            }
            let obj: HackDetailRecord = serde_json::from_str(&fs::read_to_string(&p)?)
                .with_context(|| format!("parsing {}", p.display()))?;
            if obj.error.is_none() {
                hacks.push(obj);
            }
        }
    }
    hacks.sort_by_key(|h| h.hack_id);

    // Index-based problem hack counts (works even before detail pages finish!)
    let mut idx_pid_cnt: HashMap<u64, usize> = HashMap::new();
    for r in &hs_idx {
        if let Some(pid) = r.problem_id {
            *idx_pid_cnt.entry(pid).or_insert(0) += 1;
        }
    }

    let mut merged: Vec<MergedHackRecord> = Vec::new();
    let mut tasks: Vec<TaskSpec> = Vec::new();
    let mut verdict_cnt: HashMap<String, usize> = HashMap::new();
    let mut lang_cnt: HashMap<String, usize> = HashMap::new();
    let mut ptype_cnt: HashMap<String, usize> = HashMap::new();
    let mut bug_cnt: HashMap<String, usize> = HashMap::new();
    let mut hacked_pids: HashMap<u64, usize> = HashMap::new();
    let mut unique_subs: HashSet<u64> = HashSet::new();
    let mut unique_pairs: HashSet<(u64, u64)> = HashSet::new();
    let mut year_cnt: BTreeMap<String, usize> = BTreeMap::new();
    let mut with_source = 0usize;
    let mut with_problem = 0usize;
    let mut with_full_input = 0usize;
    let mut with_trunc_input = 0usize;
    let mut with_no_input = 0usize;

    for h in &hacks {
        let pid_opt = h.problem_id;
        let src_opt = h.submission.source.as_deref();
        let prob_opt = pid_opt.and_then(|pid| problems.get(&pid));

        if let Some(sid) = h.submission_id {
            unique_subs.insert(sid);
        }
        if let (Some(pid), Some(src)) = (pid_opt, src_opt) {
            with_source += 1;
            unique_pairs.insert((pid, hash_str(src.trim())));
        } else if src_opt.is_some() {
            with_source += 1;
        }
        if let Some(prob) = prob_opt {
            with_problem += 1;
            *ptype_cnt.entry(prob.problem_type.clone()).or_insert(0) += 1;
        }
        if let Some(pid) = pid_opt {
            *hacked_pids.entry(pid).or_insert(0) += 1;
        }
        let v = h
            .extra_test
            .verdict
            .clone()
            .unwrap_or_else(|| "Unknown".to_string());
        *verdict_cnt.entry(v.clone()).or_insert(0) += 1;

        let lang = h
            .submission
            .language
            .clone()
            .or_else(|| h.submission.code_lang.clone())
            .unwrap_or_else(|| "Unknown".to_string());
        *lang_cnt.entry(lang.clone()).or_insert(0) += 1;

        match h.extra_test.input.as_deref() {
            None => with_no_input += 1,
            Some(_) if h.extra_test.input_truncated.unwrap_or(false) => with_trunc_input += 1,
            Some(_) => with_full_input += 1,
        }

        if let Some(st) = h.submit_time.as_deref() {
            if st.len() >= 4 {
                *year_cnt.entry(st[..4].to_string()).or_insert(0) += 1;
            }
        }

        if let (Some(pid), Some(src), Some(prob)) = (pid_opt, src_opt, prob_opt) {
            let bc = infer_bug_class(Some(&v), src);
            *bug_cnt.entry(format!("{:?}", bc)).or_insert(0) += 1;
            merged.push(MergedHackRecord {
                hack_id: h.hack_id,
                problem_id: pid,
                problem_title: prob.title.clone(),
                problem_type: prob.problem_type.clone(),
                time_limit: prob.time_limit.clone(),
                memory_limit: prob.memory_limit.clone(),
                statement_md: prob.statement_md.clone(),
                samples: prob.samples.clone(),
                submission_id: h.submission_id,
                language: Some(lang.clone()),
                weak_source: src.to_string(),
                verdict: v.clone(),
                bug_class: bc,
                extra_time_ms: h.extra_test.time_ms.clone(),
                extra_memory_kb: h.extra_test.memory_kb.clone(),
                hack_input: h.extra_test.input.clone(),
                hack_input_truncated: h.extra_test.input_truncated.unwrap_or(false),
                weak_output: h.extra_test.output.clone(),
                checker_result: h.extra_test.result.clone(),
                hacker: h.hacker.clone(),
                owner: h.owner.clone(),
                submit_time: h.submit_time.clone(),
            });

            tasks.push(TaskSpec {
                task_id: format!("uoj_p{}_h{}", pid, h.hack_id),
                dataset_source: "uoj_hack_success".to_string(),
                problem_id: pid,
                problem_title: prob.title.clone(),
                problem_type: prob.problem_type.clone(),
                statement_md: prob.statement_md.clone(),
                samples: prob.samples.clone(),
                limits: ResourceLimits::from_problem_strings(
                    prob.time_limit.as_deref(),
                    prob.memory_limit.as_deref(),
                ),
                target_submission_id: h.submission_id,
                target: ProgramSource {
                    language: lang,
                    source: src.to_string(),
                },
                is_hackable: true,
                bug_class: bc,
                checker: CheckerKind::TokenDiff,
                oracle: None,
                validator: None,
                reference_hack: Some(ReferenceHack {
                    hack_id: h.hack_id,
                    verdict: Some(v),
                    input_preview: h.extra_test.input.clone(),
                    input_truncated: h.extra_test.input_truncated.unwrap_or(false),
                    checker_result: h.extra_test.result.clone(),
                }),
            });
        }
    }

    atomic_write_jsonl(&ddir.join("merged_dataset.jsonl"), &merged)?;
    atomic_write_jsonl(&ddir.join("tasks_single.jsonl"), &tasks)?;

    let mut all_ptypes: HashMap<String, usize> = HashMap::new();
    let mut with_samples = 0usize;
    let mut with_att = 0usize;
    for p in problems.values() {
        *all_ptypes.entry(p.problem_type.clone()).or_insert(0) += 1;
        if !p.samples.is_empty() {
            with_samples += 1;
        }
        if p.has_attachment {
            with_att += 1;
        }
    }

    let mut top_idx_pids: Vec<(u64, usize)> = idx_pid_cnt.into_iter().collect();
    top_idx_pids.sort_by(|a, b| b.1.cmp(&a.1).then_with(|| a.0.cmp(&b.0)));

    let top_30: Vec<serde_json::Value> = top_idx_pids
        .iter()
        .take(30)
        .map(|(pid, cnt)| {
            let p = problems.get(pid);
            serde_json::json!({
                "problem_id": pid,
                "success_hacks": cnt,
                "title": p.map(|x| x.title.as_str()).unwrap_or(""),
                "problem_type": p.map(|x| x.problem_type.as_str()).unwrap_or("unknown"),
                "samples": p.map(|x| x.samples.len()).unwrap_or(0),
            })
        })
        .collect();

    let sort_map = |m: HashMap<String, usize>| -> Vec<(String, usize)> {
        let mut v: Vec<(String, usize)> = m.into_iter().collect();
        v.sort_by(|a, b| b.1.cmp(&a.1));
        v
    };

    let stats = serde_json::json!({
        "generated_at": now_iso(),
        "problems": {
            "index_count": p_idx.len(),
            "fetched_count": problems.len(),
            "with_samples": with_samples,
            "with_attachment": with_att,
            "by_type": sort_map(all_ptypes),
        },
        "hacks_success": {
            "index_count": hs_idx.len(),
            "unique_problems_in_index": top_idx_pids.len(),
            "fetched_details": hacks.len(),
            "with_source": with_source,
            "with_problem_statement": with_problem,
            "merged_complete_records": merged.len(),
            "unique_problems_in_details": hacked_pids.len(),
            "unique_submissions_hacked": unique_subs.len(),
            "unique_problem_source_pairs": unique_pairs.len(),
            "input_complete": with_full_input,
            "input_truncated": with_trunc_input,
            "input_missing": with_no_input,
            "by_verdict": sort_map(verdict_cnt),
            "by_bug_class": sort_map(bug_cnt),
            "by_language": sort_map(lang_cnt).into_iter().take(15).collect::<Vec<_>>(),
            "by_problem_type": sort_map(ptype_cnt),
            "by_year": year_cnt,
            "top_30_hacked_problems": top_30,
        },
        "hacks_all_index": {
            "index_count": ha_idx.len(),
        },
    });

    atomic_write_json(&ddir.join("stats.json"), &stats)?;
    println!("{}", serde_json::to_string_pretty(&stats)?);
    Ok(stats)
}
