use anyhow::{Context, Result};
use chrono::Utc;
use serde::{Deserialize, Serialize};
use std::collections::{BTreeMap, HashMap, HashSet};
use std::fs;
use std::path::{Path, PathBuf};
use std::time::Duration;

use crate::parse::ProblemRecord;
use crate::uoj::UojClient;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct HackCandidate {
    pub problem_id: u64,
    pub env_dir: String,
    pub submission_id: u64,
    pub payload_path: String,
    pub language: String,
    pub trigger_kind: String,
    pub summary: String,
    pub created_at: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct LiveHackRecord {
    pub hack_id: u64,
    pub problem_id: u64,
    pub submission_id: u64,
    pub env_dir: String,
    pub payload_path: String,
    pub language: String,
    pub trigger_kind: String,
    pub summary: String,
    pub submitted_at: String,
    pub verdict: String,
    pub verdict_checked_at: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SkippedCandidate {
    pub problem_id: u64,
    pub submission_id: u64,
    pub payload_path: String,
    pub reason: String,
    pub skipped_at: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ProblemQueueItem {
    pub problem_id: u64,
    pub title: String,
    pub historical_hacks: usize,
    pub time_limit: Option<String>,
    pub memory_limit: Option<String>,
    pub samples: usize,
}

pub fn read_jsonl<T: for<'de> Deserialize<'de>>(path: &Path) -> Result<Vec<T>> {
    if !path.exists() {
        return Ok(Vec::new());
    }
    let content = fs::read_to_string(path).with_context(|| format!("reading {}", path.display()))?;
    let mut out = Vec::new();
    for (idx, line) in content.lines().enumerate() {
        let t = line.trim();
        if t.is_empty() {
            continue;
        }
        let item: T = serde_json::from_str(t)
            .with_context(|| format!("parsing {} line {}", path.display(), idx + 1))?;
        out.push(item);
    }
    Ok(out)
}

pub fn write_jsonl<T: Serialize>(path: &Path, items: &[T]) -> Result<()> {
    if let Some(par) = path.parent() {
        fs::create_dir_all(par)?;
    }
    let mut out = String::new();
    for item in items {
        out.push_str(&serde_json::to_string(item)?);
        out.push('\n');
    }
    fs::write(path, out)?;
    Ok(())
}

fn append_jsonl<T: Serialize>(path: &Path, item: &T) -> Result<()> {
    if let Some(par) = path.parent() {
        fs::create_dir_all(par)?;
    }
    use std::io::Write;
    let mut f = fs::OpenOptions::new()
        .create(true)
        .append(true)
        .open(path)?;
    writeln!(f, "{}", serde_json::to_string(item)?)?;
    Ok(())
}

fn is_pending_verdict(v: &str) -> bool {
    let low = v.trim().to_ascii_lowercase();
    low.is_empty()
        || low.contains("waiting")
        || low.contains("judging")
        || low.contains("pending")
        || low.contains("rejudging")
        || low.contains("compiling")
}

pub fn init_problem_queue(root: &Path) -> Result<usize> {
    let hacks_idx_path = root.join("dataset/hacks_success_index.jsonl");
    let mut hack_counts: HashMap<u64, usize> = HashMap::new();
    if hacks_idx_path.exists() {
        #[derive(Deserialize)]
        struct HackRowMin {
            problem_id: Option<u64>,
        }
        for line in fs::read_to_string(&hacks_idx_path)?.lines() {
            let t = line.trim();
            if t.is_empty() {
                continue;
            }
            if let Ok(r) = serde_json::from_str::<HackRowMin>(t) {
                if let Some(pid) = r.problem_id {
                    *hack_counts.entry(pid).or_insert(0) += 1;
                }
            }
        }
    }

    let probs_dir = root.join("dataset/problems");
    let mut items = Vec::new();
    for ent in fs::read_dir(&probs_dir).with_context(|| format!("reading {}", probs_dir.display()))? {
        let p = ent?.path();
        if p.extension().and_then(|s| s.to_str()) != Some("json") {
            continue;
        }
        let rec: ProblemRecord = serde_json::from_str(&fs::read_to_string(&p)?)?;
        if rec.problem_type != "traditional" || rec.id == 1 || rec.statement_md.trim().is_empty() {
            continue;
        }
        items.push(ProblemQueueItem {
            problem_id: rec.id,
            title: rec.title,
            historical_hacks: *hack_counts.get(&rec.id).unwrap_or(&0),
            time_limit: rec.time_limit,
            memory_limit: rec.memory_limit,
            samples: rec.samples.len(),
        });
    }

    items.sort_by(|a, b| {
        b.historical_hacks
            .cmp(&a.historical_hacks)
            .then_with(|| a.problem_id.cmp(&b.problem_id))
    });

    let out_path = root.join("results/problem_queue.jsonl");
    write_jsonl(&out_path, &items)?;
    println!(
        "[init-queue] wrote {} traditional problems (top=#{} with {} hacks) -> {}",
        items.len(),
        items.first().map(|x| x.problem_id).unwrap_or(0),
        items.first().map(|x| x.historical_hacks).unwrap_or(0),
        out_path.display()
    );
    Ok(items.len())
}

fn scan_env_dirs(root: &Path) -> Result<Vec<PathBuf>> {
    let envs_root = root.join("envs");
    if !envs_root.exists() {
        return Ok(Vec::new());
    }
    let mut dirs: Vec<PathBuf> = fs::read_dir(&envs_root)?
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| p.is_dir())
        .collect();
    dirs.sort();
    Ok(dirs)
}

fn load_all_candidates(root: &Path) -> Result<Vec<HackCandidate>> {
    let mut out = Vec::new();
    for dir in scan_env_dirs(root)? {
        let cand_path = dir.join("hack_candidates.jsonl");
        if cand_path.exists() {
            out.extend(read_jsonl::<HackCandidate>(&cand_path)?);
        }
    }
    Ok(out)
}

pub fn render_hacks_md(root: &Path) -> Result<()> {
    let env_dirs = scan_env_dirs(root)?;
    let n_envs = env_dirs
        .iter()
        .filter(|d| d.join("val.cpp").exists() && d.join("problem.conf").exists())
        .count();

    let live: Vec<LiveHackRecord> = read_jsonl(&root.join("results/live_hacks.jsonl"))?;
    let candidates = load_all_candidates(root)?;
    let skipped: Vec<SkippedCandidate> = read_jsonl(&root.join("results/skipped_candidates.jsonl"))?;

    let submitted_sids: HashSet<u64> = live.iter().map(|r| r.submission_id).collect();
    let skipped_sids: HashSet<u64> = skipped.iter().map(|r| r.submission_id).collect();
    let queued: Vec<&HackCandidate> = candidates
        .iter()
        .filter(|c| !submitted_sids.contains(&c.submission_id) && !skipped_sids.contains(&c.submission_id))
        .collect();

    let n_succ = live
        .iter()
        .filter(|r| r.verdict.to_ascii_lowercase().contains("success"))
        .count();
    let n_fail = live
        .iter()
        .filter(|r| r.verdict.to_ascii_lowercase().contains("fail"))
        .count();
    let n_pend = live
        .iter()
        .filter(|r| is_pending_verdict(&r.verdict))
        .count();

    let mut md = String::new();
    md.push_str("# UOJ Local & Live Hack Report\n\n");
    md.push_str(&format!("- Updated: `{}`\n", Utc::now().to_rfc3339()));
    md.push_str(&format!("- Emulated Environments: **{}**\n", n_envs));
    md.push_str(&format!(
        "- Local Verified Candidates: **{}** (`{}` queued, `{}` skipped)\n",
        candidates.len(),
        queued.len(),
        skipped.len()
    ));
    md.push_str(&format!(
        "- Live UOJ Submissions: **{}** (`{}` Success!, `{}` Failed., `{}` Pending)\n\n",
        live.len(),
        n_succ,
        n_fail,
        n_pend
    ));

    md.push_str("## Live Submitted Hacks\n\n");
    if live.is_empty() {
        md.push_str("_No live hacks submitted yet._\n\n");
    } else {
        md.push_str("| Hack ID | Problem | Submission | Language | Trigger | Verdict | Payload | Summary |\n");
        md.push_str("|---:|---:|---:|---|---|---|---|---|\n");
        for r in live.iter().rev() {
            let clean_sum = r.summary.replace('|', "\\|").replace('\n', " ");
            md.push_str(&format!(
                "| [#{}](https://uoj.ac/hack/{}) | [#{}](https://uoj.ac/problem/{}) | [#{}](https://uoj.ac/submission/{}) | `{}` | `{}` | **{}** | `{}` | {} |\n",
                r.hack_id,
                r.hack_id,
                r.problem_id,
                r.problem_id,
                r.submission_id,
                r.submission_id,
                r.language,
                r.trigger_kind,
                r.verdict,
                r.payload_path,
                clean_sum
            ));
        }
        md.push('\n');
    }

    md.push_str("## Queued Local Verified Candidates\n\n");
    if queued.is_empty() {
        md.push_str("_Queue is currently empty._\n\n");
    } else {
        md.push_str("| Problem | Submission | Language | Trigger | Payload | Summary |\n");
        md.push_str("|---:|---:|---|---|---|---|\n");
        for c in &queued {
            let clean_sum = c.summary.replace('|', "\\|").replace('\n', " ");
            md.push_str(&format!(
                "| [#{}](https://uoj.ac/problem/{}) | [#{}](https://uoj.ac/submission/{}) | `{}` | `{}` | `{}` | {} |\n",
                c.problem_id,
                c.problem_id,
                c.submission_id,
                c.submission_id,
                c.language,
                c.trigger_kind,
                c.payload_path,
                clean_sum
            ));
        }
        md.push('\n');
    }

    if !skipped.is_empty() {
        md.push_str("## Skipped Candidates\n\n");
        md.push_str("| Problem | Submission | Reason | Payload |\n");
        md.push_str("|---:|---:|---|---|\n");
        for s in skipped.iter().rev().take(50) {
            md.push_str(&format!(
                "| #{} | #{} | `{}` | `{}` |\n",
                s.problem_id, s.submission_id, s.reason, s.payload_path
            ));
        }
        md.push('\n');
    }

    // Group env summary
    let mut per_env: BTreeMap<String, usize> = BTreeMap::new();
    for dir in &env_dirs {
        let name = dir
            .file_name()
            .map(|s| s.to_string_lossy().to_string())
            .unwrap_or_default();
        let cnt = if dir.join("hack_candidates.jsonl").exists() {
            read_jsonl::<HackCandidate>(&dir.join("hack_candidates.jsonl"))
                .map(|v| v.len())
                .unwrap_or(0)
        } else {
            0
        };
        per_env.insert(name, cnt);
    }
    md.push_str("## Emulated Problem Environments\n\n");
    md.push_str("| Env | Local Candidates |\n|---|---:|\n");
    for (name, cnt) in per_env {
        md.push_str(&format!("| `{}` | {} |\n", name, cnt));
    }

    fs::write(root.join("HACKS.md"), md)?;
    Ok(())
}

pub fn submit_next(root: &Path, client: &mut UojClient, dry_run: bool) -> Result<()> {
    let live_path = root.join("results/live_hacks.jsonl");
    let skipped_path = root.join("results/skipped_candidates.jsonl");

    // Step A: Refresh pending live verdicts
    let mut live: Vec<LiveHackRecord> = read_jsonl(&live_path)?;
    if live.iter().any(|r| is_pending_verdict(&r.verdict)) {
        client.ensure_logged_in()?;
        let user = client.username.clone();
        let feed = client.feed(None, user.as_deref(), None, 2, Duration::from_millis(400))?;
        let mut feed_map: HashMap<u64, String> = HashMap::new();
        for row in feed {
            if let Some(res) = row.result {
                feed_map.insert(row.hack_id, res);
            }
        }
        let now = Utc::now().to_rfc3339();
        let mut updated = false;
        for rec in &mut live {
            if is_pending_verdict(&rec.verdict) {
                if let Some(new_v) = feed_map.get(&rec.hack_id) {
                    if rec.verdict != *new_v {
                        println!(
                            "[submit-next] updated hack #{} (p{} sub#{}): {} -> {}",
                            rec.hack_id, rec.problem_id, rec.submission_id, rec.verdict, new_v
                        );
                        rec.verdict = new_v.clone();
                        rec.verdict_checked_at = now.clone();
                        updated = true;
                    }
                }
            }
        }
        if updated {
            write_jsonl(&live_path, &live)?;
        }
    }

    // Step B: Collect all candidates and filter
    let candidates = load_all_candidates(root)?;
    let skipped: Vec<SkippedCandidate> = read_jsonl(&skipped_path)?;

    let submitted_sids: HashSet<u64> = live.iter().map(|r| r.submission_id).collect();
    let skipped_sids: HashSet<u64> = skipped.iter().map(|r| r.submission_id).collect();
    let busy_pids_local: HashSet<u64> = live
        .iter()
        .filter(|r| is_pending_verdict(&r.verdict))
        .map(|r| r.problem_id)
        .collect();

    let mut idle_cache: HashMap<u64, (bool, String)> = HashMap::new();
    let mut submitted_one = false;

    for c in candidates {
        if submitted_sids.contains(&c.submission_id) || skipped_sids.contains(&c.submission_id) {
            continue;
        }
        if busy_pids_local.contains(&c.problem_id) {
            println!(
                "[submit-next] skip p{} sub#{} (local pending hack on p{})",
                c.problem_id, c.submission_id, c.problem_id
            );
            continue;
        }

        let (idle, reason) = if let Some(cached) = idle_cache.get(&c.problem_id) {
            cached.clone()
        } else {
            let res = client.is_problem_idle(c.problem_id)?;
            idle_cache.insert(c.problem_id, res.clone());
            res
        };
        if !idle {
            println!(
                "[submit-next] skip p{} sub#{} (busy: {})",
                c.problem_id, c.submission_id, reason
            );
            continue;
        }

        let payload_abs = root.join(&c.payload_path);
        if !payload_abs.exists() {
            println!(
                "[submit-next] skip p{} sub#{} (missing payload {})",
                c.problem_id, c.submission_id, c.payload_path
            );
            append_jsonl(
                &skipped_path,
                &SkippedCandidate {
                    problem_id: c.problem_id,
                    submission_id: c.submission_id,
                    payload_path: c.payload_path.clone(),
                    reason: "missing_payload".to_string(),
                    skipped_at: Utc::now().to_rfc3339(),
                },
            )?;
            continue;
        }

        let src = client.submission_source(c.submission_id)?;
        if !src.hackable {
            println!(
                "[submit-next] skip p{} sub#{} (not_hackable)",
                c.problem_id, c.submission_id
            );
            append_jsonl(
                &skipped_path,
                &SkippedCandidate {
                    problem_id: c.problem_id,
                    submission_id: c.submission_id,
                    payload_path: c.payload_path.clone(),
                    reason: "not_hackable".to_string(),
                    skipped_at: Utc::now().to_rfc3339(),
                },
            )?;
            continue;
        }

        if dry_run {
            println!(
                "DRY_RUN would submit sub#{} p{} ({}, lang={})",
                c.submission_id, c.problem_id, c.payload_path, c.language
            );
            submitted_one = true;
            break;
        }

        let payload_text = fs::read_to_string(&payload_abs)
            .with_context(|| format!("reading payload {}", payload_abs.display()))?;
        let hid = client.submit_hack(c.submission_id, &payload_text, &c.language, true)?;
        let now = Utc::now().to_rfc3339();
        let rec = LiveHackRecord {
            hack_id: hid,
            problem_id: c.problem_id,
            submission_id: c.submission_id,
            env_dir: c.env_dir.clone(),
            payload_path: c.payload_path.clone(),
            language: c.language.clone(),
            trigger_kind: c.trigger_kind.clone(),
            summary: c.summary.clone(),
            submitted_at: now.clone(),
            verdict: "Waiting".to_string(),
            verdict_checked_at: now,
        };
        append_jsonl(&live_path, &rec)?;
        render_hacks_md(root)?;
        println!(
            "SUBMITTED hack #{} sub#{} p{} ({})",
            hid, c.submission_id, c.problem_id, c.trigger_kind
        );
        return Ok(());
    }

    if !submitted_one {
        println!("[submit-next] nothing submitted this tick.");
    }
    render_hacks_md(root)?;
    Ok(())
}
