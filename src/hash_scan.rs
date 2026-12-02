use anyhow::{Context, Result};
use chrono::Utc;
use rayon::prelude::*;
use regex::Regex;
use serde::{Deserialize, Serialize};
use std::collections::{BTreeMap, HashMap, HashSet};
use std::fs;
use std::path::{Path, PathBuf};
use std::sync::{LazyLock, Mutex};
use std::thread;
use std::time::Duration;

use crate::parse::ProblemRecord;
use crate::queue::{LiveHackRecord, ProblemQueueItem, SkippedCandidate, read_jsonl};
use crate::uoj::UojClient;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct HashTarget {
    pub problem_id: u64,
    pub problem_title: String,
    pub historical_hacks: usize,
    pub submission_id: u64,
    pub language: String,
    pub vuln_class: String,
    pub score: u32,
    pub has_reserve: bool,
    pub matched_lines: Vec<String>,
    pub source_cache_path: String,
    pub scanned_at: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
struct CachedMetaEntry {
    hackable: bool,
    language: String,
}

#[derive(Debug, Clone)]
struct ProblemMetaSummary {
    title: String,
    problem_type: String,
    historical_hacks: usize,
}

fn strip_cpp_comments_preserve_lines(src: &str) -> Vec<String> {
    let bytes = src.as_bytes();
    let mut out = Vec::with_capacity(bytes.len());
    let mut i = 0;
    let mut in_block = false;
    let mut in_str = false;
    let mut in_chr = false;
    while i < bytes.len() {
        let b = bytes[i];
        if in_block {
            if b == b'\n' {
                out.push(b'\n');
                i += 1;
            } else if b == b'*' && i + 1 < bytes.len() && bytes[i + 1] == b'/' {
                in_block = false;
                i += 2;
            } else {
                i += 1;
            }
            continue;
        }
        if in_str {
            out.push(b);
            if b == b'\\' && i + 1 < bytes.len() {
                out.push(bytes[i + 1]);
                i += 2;
                continue;
            }
            if b == b'"' {
                in_str = false;
            }
            i += 1;
            continue;
        }
        if in_chr {
            out.push(b);
            if b == b'\\' && i + 1 < bytes.len() {
                out.push(bytes[i + 1]);
                i += 2;
                continue;
            }
            if b == b'\'' {
                in_chr = false;
            }
            i += 1;
            continue;
        }
        if b == b'"' {
            in_str = true;
            out.push(b);
            i += 1;
            continue;
        }
        if b == b'\'' {
            in_chr = true;
            out.push(b);
            i += 1;
            continue;
        }
        if b == b'/' && i + 1 < bytes.len() && bytes[i + 1] == b'/' {
            while i < bytes.len() && bytes[i] != b'\n' {
                i += 1;
            }
            continue;
        }
        if b == b'/' && i + 1 < bytes.len() && bytes[i + 1] == b'*' {
            in_block = true;
            i += 2;
            continue;
        }
        out.push(b);
        i += 1;
    }
    String::from_utf8_lossy(&out)
        .lines()
        .map(|s| s.to_string())
        .collect()
}

pub fn analyze_hash_vulns(src: &str) -> Vec<(String, u32, bool, Vec<String>)> {
    static RE_STRONG_HASH: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"splitmix64|steady_clock|high_resolution_clock|FIXED_RANDOM|custom_hash|chash|struct\s+\w*hash\w*\s*\{").unwrap()
    });
    static RE_RUNTIME_RAND: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"steady_clock|high_resolution_clock|random_device|time\s*\(\s*(?:0|NULL|nullptr)\s*\)").unwrap()
    });
    static RE_UMAP: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"\bunordered_(?:multi)?(?:map|set)\s*<|\b(?:std::)?hash\s*<").unwrap()
    });
    static RE_UMAP_TUNING: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"\.(?:reserve|rehash|max_load_factor)\s*\(").unwrap());
    static RE_PBDS: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"\b(?:gp|cc)_hash_table\s*<").unwrap());
    static RE_ULL_HINT: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"\b(?:unsigned\s+long\s+long|uint64_t|ull)\b").unwrap());
    static RE_ROLL_HASH: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"(?:\*\s*(?:131|1331|13331|233|2333|29|31|37|137|base|BASE|seed|SEED|P|B)\b|\b(?:base|BASE|hs|hsh|hash)\w*\b[^;\n]*\*|\*[^;\n]*\b(?:base|BASE|seed|SEED)\b)").unwrap()
    });
    static RE_POLY_CTX: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"\b(?:hash|hsh|hs|base|BASE)\w*\b|\b(?:131|13331|233)\b").unwrap());
    static RE_PRIME_MOD: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"(?:1000000007|1000000009|998244353|19260817|1004535809|993244853|100000007|1000000021|1000000033|1000000087|1000000093|1000000097|2147483647|1e9\s*\+\s*7|1e9\s*\+\s*9)").unwrap()
    });
    static RE_SMALL_MOD: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"(?:%\s*(?:1000003|1000007|999983|19260817|233333|100003|199999|999997|10000019|HMOD|MOD)\b|&\s*\(\s*\(\s*1\s*<<\s*\d+\s*\)\s*-\s*1\s*\))").unwrap()
    });
    static RE_OPEN_TBL: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"head\[|nxt\[|next\[|find\(|insert\(").unwrap());
    static RE_FIXED_RNG: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"\b(?:mt19937(?:_64)?\s+\w+\s*\(\s*\d+\s*\)|srand\s*\(\s*\d+\s*\)|rand\s*\(\s*\))").unwrap()
    });
    static RE_XOR_CTX: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"\^=|\bval\[|\bhash").unwrap());

    let lines = strip_cpp_comments_preserve_lines(src);
    let clean = lines.join("\n");
    let strong_hash = RE_STRONG_HASH.is_match(&clean);
    let runtime_rand = RE_RUNTIME_RAND.is_match(&clean);
    let has_reserve = clean.contains(".reserve(") || clean.contains(".rehash(");

    let mut hits = Vec::new();

    if RE_UMAP.is_match(&clean) && !strong_hash {
        let mut ml = Vec::new();
        for (idx, line) in lines.iter().enumerate() {
            if RE_UMAP.is_match(line) || RE_UMAP_TUNING.is_match(line) {
                ml.push(format!("L{}: {}", idx + 1, line.trim()));
                if ml.len() >= 6 {
                    break;
                }
            }
        }
        hits.push(("UNORDERED_MAP_UNSALTED".to_string(), 100, has_reserve, ml));
    }

    if RE_PBDS.is_match(&clean) && !strong_hash {
        let mut ml = Vec::new();
        for (idx, line) in lines.iter().enumerate() {
            if RE_PBDS.is_match(line) {
                ml.push(format!("L{}: {}", idx + 1, line.trim()));
                if ml.len() >= 6 {
                    break;
                }
            }
        }
        hits.push(("PBDS_HASH_UNSALTED".to_string(), 98, has_reserve, ml));
    }

    if RE_ULL_HINT.is_match(&clean) {
        let mut ml = Vec::new();
        let mut mod_on_hash_line = false;
        for (idx, line) in lines.iter().enumerate() {
            if RE_ROLL_HASH.is_match(line) {
                if line.contains('%') {
                    mod_on_hash_line = true;
                }
                ml.push(format!("L{}: {}", idx + 1, line.trim()));
            }
        }
        if !ml.is_empty() && !mod_on_hash_line {
            ml.truncate(6);
            hits.push(("ULL_NATURAL_STRING_HASH".to_string(), 95, false, ml));
        }
    }

    if RE_POLY_CTX.is_match(&clean) && !runtime_rand {
        let mut distinct_mods = HashSet::new();
        for m in RE_PRIME_MOD.find_iter(&clean) {
            let norm = m.as_str().replace(' ', "");
            let canon = match norm.as_str() {
                "1e9+7" => "1000000007".to_string(),
                "1e9+9" => "1000000009".to_string(),
                _ => norm,
            };
            distinct_mods.insert(canon);
        }
        if distinct_mods.len() == 1 {
            let mut ml = Vec::new();
            for (idx, line) in lines.iter().enumerate() {
                if RE_PRIME_MOD.is_match(line) || RE_ROLL_HASH.is_match(line) {
                    ml.push(format!("L{}: {}", idx + 1, line.trim()));
                    if ml.len() >= 6 {
                        break;
                    }
                }
            }
            hits.push(("SINGLE_MOD_POLY_HASH".to_string(), 90, false, ml));
        }
    }

    if RE_SMALL_MOD.is_match(&clean) && RE_OPEN_TBL.is_match(&clean) {
        let mut ml = Vec::new();
        for (idx, line) in lines.iter().enumerate() {
            if RE_SMALL_MOD.is_match(line) || line.contains("head[") {
                ml.push(format!("L{}: {}", idx + 1, line.trim()));
                if ml.len() >= 6 {
                    break;
                }
            }
        }
        hits.push(("SMALL_MOD_OPEN_HASH_TABLE".to_string(), 88, false, ml));
    }

    if RE_FIXED_RNG.is_match(&clean) && RE_XOR_CTX.is_match(&clean) && !runtime_rand {
        let mut ml = Vec::new();
        for (idx, line) in lines.iter().enumerate() {
            if RE_FIXED_RNG.is_match(line) || RE_XOR_CTX.is_match(line) {
                ml.push(format!("L{}: {}", idx + 1, line.trim()));
                if ml.len() >= 6 {
                    break;
                }
            }
        }
        hits.push(("FIXED_XOR_ZOBRIST_HASH".to_string(), 80, false, ml));
    }

    hits
}

fn load_problem_meta_map(root: &Path) -> Result<HashMap<u64, ProblemMetaSummary>> {
    let mut hacks_map: HashMap<u64, usize> = HashMap::new();
    let qpath = root.join("results/problem_queue.jsonl");
    if qpath.exists() {
        for q in read_jsonl::<ProblemQueueItem>(&qpath)? {
            hacks_map.insert(q.problem_id, q.historical_hacks);
        }
    }
    let mut out = HashMap::new();
    let pdir = root.join("dataset/problems");
    if pdir.exists() {
        for ent in fs::read_dir(&pdir)? {
            let p = ent?.path();
            if p.extension().and_then(|s| s.to_str()) != Some("json") {
                continue;
            }
            if let Ok(rec) = serde_json::from_str::<ProblemRecord>(&fs::read_to_string(&p)?) {
                out.insert(
                    rec.id,
                    ProblemMetaSummary {
                        title: rec.title,
                        problem_type: rec.problem_type,
                        historical_hacks: *hacks_map.get(&rec.id).unwrap_or(&0),
                    },
                );
            }
        }
    }
    Ok(out)
}

fn load_excluded_sids(root: &Path) -> Result<HashSet<u64>> {
    let live: Vec<LiveHackRecord> = read_jsonl(&root.join("results/live_hacks.jsonl"))?;
    let skipped: Vec<SkippedCandidate> = read_jsonl(&root.join("results/skipped_candidates.jsonl"))?;
    let mut s: HashSet<u64> = live.iter().map(|r| r.submission_id).collect();
    for x in skipped {
        s.insert(x.submission_id);
    }
    Ok(s)
}

fn flush_targets_atomic(targets_path: &Path, target_by_sid: &HashMap<u64, HashTarget>) -> Result<Vec<HashTarget>> {
    if let Some(par) = targets_path.parent() {
        fs::create_dir_all(par)?;
    }
    let mut all_targets: Vec<HashTarget> = target_by_sid.values().cloned().collect();
    all_targets.sort_by(|a, b| {
        b.score
            .cmp(&a.score)
            .then_with(|| b.historical_hacks.cmp(&a.historical_hacks))
            .then_with(|| a.problem_id.cmp(&b.problem_id))
            .then_with(|| a.submission_id.cmp(&b.submission_id))
    });
    let mut buf = String::new();
    for item in &all_targets {
        buf.push_str(&serde_json::to_string(item)?);
        buf.push('\n');
    }
    let tmp = targets_path.with_extension("jsonl.tmp");
    fs::write(&tmp, buf)?;
    fs::rename(&tmp, targets_path)?;
    Ok(all_targets)
}

fn fetch_and_cache_batch(
    root: &Path,
    base_client: &UojClient,
    jobs: Vec<(u64, u64)>, // (pid, sid)
    concurrency: usize,
    delay: Duration,
) -> Result<Vec<(u64, u64, String, bool, String)>> {
    let mut results = Vec::with_capacity(jobs.len());
    let mut to_fetch = Vec::new();
    let mut meta_cache: HashMap<u64, BTreeMap<String, CachedMetaEntry>> = HashMap::new();

    for (pid, sid) in jobs {
        let cache_dir = root.join(format!("dataset/solutions_cache/{}", pid));
        fs::create_dir_all(&cache_dir)?;
        let meta = meta_cache.entry(pid).or_insert_with(|| {
            let mp = cache_dir.join("meta.json");
            if mp.exists() {
                serde_json::from_str(&fs::read_to_string(&mp).unwrap_or_default()).unwrap_or_default()
            } else {
                BTreeMap::new()
            }
        });
        let src_file = cache_dir.join(format!("{}.cpp", sid));
        let sid_key = sid.to_string();
        if src_file.exists() {
            if let Some(m) = meta.get(&sid_key) {
                if let Ok(txt) = fs::read_to_string(&src_file) {
                    results.push((pid, sid, txt, m.hackable, m.language.clone()));
                    continue;
                }
            }
        }
        to_fetch.push((pid, sid));
    }

    if to_fetch.is_empty() {
        return Ok(results);
    }

    let queue = Mutex::new(to_fetch);
    let fetched = Mutex::new(Vec::<(u64, u64, String, bool, String)>::new());

    thread::scope(|s| {
        for _ in 0..concurrency.max(1) {
            let mut cli = base_client.clone();
            let queue = &queue;
            let fetched = &fetched;
            s.spawn(move || {
                loop {
                    let next = {
                        let mut q = queue.lock().unwrap();
                        q.pop()
                    };
                    let Some((pid, sid)) = next else {
                        break;
                    };
                    match cli.submission_source(sid) {
                        Ok(src) => {
                            fetched
                                .lock()
                                .unwrap()
                                .push((pid, sid, src.source, src.hackable, src.language));
                        }
                        Err(e) => {
                            eprintln!("  [WARN] fetch p{} sub#{}: {}", pid, sid, e);
                        }
                    }
                    thread::sleep(delay);
                }
            });
        }
    });

    let new_items = fetched.into_inner().unwrap();
    let mut dirty_pids = HashSet::new();
    for (pid, sid, txt, hackable, lang) in new_items {
        let cache_dir = root.join(format!("dataset/solutions_cache/{}", pid));
        fs::write(cache_dir.join(format!("{}.cpp", sid)), &txt)?;
        meta_cache
            .entry(pid)
            .or_default()
            .insert(sid.to_string(), CachedMetaEntry { hackable, language: lang.clone() });
        dirty_pids.insert(pid);
        results.push((pid, sid, txt, hackable, lang));
    }
    for pid in dirty_pids {
        let mp = root.join(format!("dataset/solutions_cache/{}/meta.json", pid));
        if let Some(m) = meta_cache.get(&pid) {
            fs::write(mp, serde_json::to_string_pretty(m)?)?;
        }
    }
    Ok(results)
}

fn record_hits(
    target_by_sid: &mut HashMap<u64, HashTarget>,
    excluded_sids: &HashSet<u64>,
    prob_meta: &HashMap<u64, ProblemMetaSummary>,
    items: Vec<(u64, u64, String, bool, String)>,
) -> usize {
    let mut newly_added = 0usize;
    for (pid, sid, source_text, hackable, code_lang) in items {
        if !hackable || excluded_sids.contains(&sid) {
            continue;
        }
        let vulns = analyze_hash_vulns(&source_text);
        if let Some((vuln_class, score, has_reserve, matched_lines)) =
            vulns.into_iter().max_by_key(|v| v.1)
        {
            if !target_by_sid.contains_key(&sid) {
                newly_added += 1;
            }
            let pm = prob_meta.get(&pid);
            target_by_sid.insert(
                sid,
                HashTarget {
                    problem_id: pid,
                    problem_title: pm.map(|x| x.title.clone()).unwrap_or_else(|| format!("Problem {}", pid)),
                    historical_hacks: pm.map(|x| x.historical_hacks).unwrap_or(0),
                    submission_id: sid,
                    language: code_lang,
                    vuln_class,
                    score,
                    has_reserve,
                    matched_lines,
                    source_cache_path: format!("dataset/solutions_cache/{}/{}.cpp", pid, sid),
                    scanned_at: Utc::now().to_rfc3339(),
                },
            );
        }
    }
    newly_added
}

pub fn crawl_ac_global(
    root: &Path,
    client: &mut UojClient,
    start_page: u32,
    max_pages: u32,
    concurrency: usize,
    delay: Duration,
) -> Result<usize> {
    client.ensure_logged_in()?;
    let prob_meta = load_problem_meta_map(root)?;
    let excluded_sids = load_excluded_sids(root)?;
    let targets_path = root.join("results/hash_targets.jsonl");
    let existing: Vec<HashTarget> = read_jsonl(&targets_path)?;
    let mut target_by_sid: HashMap<u64, HashTarget> =
        existing.into_iter().map(|t| (t.submission_id, t)).collect();

    let mut total_cached_this_run = 0usize;
    let mut total_new_hits = 0usize;

    println!(
        "[crawl-ac] pulling global 100-pt C++ AC pages {}..{} (concurrency={}, delay={:.2}s)...",
        start_page,
        start_page + max_pages - 1,
        concurrency,
        delay.as_secs_f64()
    );

    for page in start_page..(start_page + max_pages) {
        let rows = client.submissions_global_page(page, 100, 100)?;
        if rows.is_empty() {
            println!("[crawl-ac] page {} empty, stopping.", page);
            break;
        }
        let mut jobs = Vec::new();
        for row in rows {
            let pid = row.problem_id;
            if pid <= 1 {
                continue;
            }
            if let Some(pm) = prob_meta.get(&pid) {
                if pm.problem_type != "traditional" {
                    continue;
                }
            }
            let lang = row.cells.get(6).map(|s| s.as_str()).unwrap_or("");
            if !lang.to_lowercase().contains("c++") {
                continue;
            }
            jobs.push((pid, row.id));
        }

        let n_jobs = jobs.len();
        let fetched = fetch_and_cache_batch(root, client, jobs, concurrency, delay)?;
        total_cached_this_run += fetched.len();
        let added = record_hits(&mut target_by_sid, &excluded_sids, &prob_meta, fetched);
        total_new_hits += added;
        flush_targets_atomic(&targets_path, &target_by_sid)?;
        println!(
            "  [crawl-ac] page {:>3} | page_cpp={:<2} | processed={:<4} | hash_targets={} (+{} this page)",
            page,
            n_jobs,
            total_cached_this_run,
            target_by_sid.len(),
            added
        );
        thread::sleep(delay);
    }

    println!(
        "[crawl-ac] finished: processed {} C++ AC sources, {} total hash targets (+{} new) -> {}",
        total_cached_this_run,
        target_by_sid.len(),
        total_new_hits,
        targets_path.display()
    );
    Ok(target_by_sid.len())
}

pub fn scan_hash_targets(
    root: &Path,
    client: &mut UojClient,
    start_rank: usize,
    limit_problems: usize,
    sols_per_problem: usize,
    concurrency: usize,
    delay: Duration,
) -> Result<usize> {
    client.ensure_logged_in()?;
    let queue_path = root.join("results/problem_queue.jsonl");
    let queue: Vec<ProblemQueueItem> = read_jsonl(&queue_path)
        .with_context(|| format!("run `uoj-hack init-queue` first ({})", queue_path.display()))?;
    let prob_meta = load_problem_meta_map(root)?;
    let excluded_sids = load_excluded_sids(root)?;
    let targets_path = root.join("results/hash_targets.jsonl");
    let existing: Vec<HashTarget> = read_jsonl(&targets_path)?;
    let mut target_by_sid: HashMap<u64, HashTarget> =
        existing.into_iter().map(|t| (t.submission_id, t)).collect();

    let end_rank = (start_rank + limit_problems).min(queue.len());
    let slice = &queue[start_rank.min(queue.len())..end_rank];
    println!(
        "[scan-hash] scanning queue rank {}..{} ({} problems, <= {} sols/prob, concurrency={})...",
        start_rank,
        end_rank,
        slice.len(),
        sols_per_problem,
        concurrency
    );

    let mut newly_added = 0usize;
    for item in slice {
        let pid = item.problem_id;
        let mut jobs = Vec::new();
        let mut seen_authors = HashSet::new();
        let mut seen_sids = HashSet::new();

        for page in 1..=4 {
            if jobs.len() >= sols_per_problem {
                break;
            }
            let rows = client.submissions_page(pid, None, page, 100, 100)?;
            if rows.is_empty() {
                break;
            }
            for row in rows {
                if jobs.len() >= sols_per_problem {
                    break;
                }
                if !seen_sids.insert(row.id) {
                    continue;
                }
                let lang = row.cells.get(6).map(|s| s.as_str()).unwrap_or("");
                if !lang.to_lowercase().contains("c++") {
                    continue;
                }
                let author = row.cells.get(2).cloned().unwrap_or_default();
                if !author.is_empty() && !seen_authors.insert(author) {
                    continue;
                }
                jobs.push((pid, row.id));
            }
            if jobs.len() < sols_per_problem && page < 4 {
                thread::sleep(delay);
            }
        }

        let fetched = fetch_and_cache_batch(root, client, jobs, concurrency, delay)?;
        let n_checked = fetched.len();
        let added = record_hits(&mut target_by_sid, &excluded_sids, &prob_meta, fetched);
        newly_added += added;
        flush_targets_atomic(&targets_path, &target_by_sid)?;
        println!(
            "  [scan] p{:<4} ({} cached/checked, +{} new hash hit(s), total_targets={})",
            pid,
            n_checked,
            added,
            target_by_sid.len()
        );
    }

    let all_targets = flush_targets_atomic(&targets_path, &target_by_sid)?;
    print_summary(&all_targets, newly_added, &targets_path);
    Ok(all_targets.len())
}

pub fn rescan_cache(root: &Path) -> Result<usize> {
    let cache_root = root.join("dataset/solutions_cache");
    if !cache_root.exists() {
        println!("[rescan-cache] no cache directory at {}", cache_root.display());
        return Ok(0);
    }
    let prob_meta = load_problem_meta_map(root)?;
    let excluded_sids = load_excluded_sids(root)?;
    let targets_path = root.join("results/hash_targets.jsonl");

    let mut prob_dirs: Vec<PathBuf> = fs::read_dir(&cache_root)?
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| p.is_dir())
        .collect();
    prob_dirs.sort();

    let hits: Vec<HashTarget> = prob_dirs
        .par_iter()
        .flat_map(|pdir| -> Vec<HashTarget> {
            let pid = pdir
                .file_name()
                .and_then(|s| s.to_str())
                .and_then(|s| s.parse::<u64>().ok())
                .unwrap_or(0);
            if pid <= 1 {
                return Vec::new();
            }
            let meta: BTreeMap<String, CachedMetaEntry> =
                serde_json::from_str(&fs::read_to_string(pdir.join("meta.json")).unwrap_or_default())
                    .unwrap_or_default();
            let pm = prob_meta.get(&pid);
            let mut local = Vec::new();
            if let Ok(ents) = fs::read_dir(pdir) {
                for ent in ents.flatten() {
                    let path = ent.path();
                    if path.extension().and_then(|s| s.to_str()) != Some("cpp") {
                        continue;
                    }
                    let Some(sid) = path
                        .file_stem()
                        .and_then(|s| s.to_str())
                        .and_then(|s| s.parse::<u64>().ok())
                    else {
                        continue;
                    };
                    if excluded_sids.contains(&sid) {
                        continue;
                    }
                    let Some(m) = meta.get(&sid.to_string()) else {
                        continue;
                    };
                    if !m.hackable {
                        continue;
                    }
                    let Ok(src) = fs::read_to_string(&path) else {
                        continue;
                    };
                    if let Some((vuln_class, score, has_reserve, matched_lines)) =
                        analyze_hash_vulns(&src).into_iter().max_by_key(|v| v.1)
                    {
                        local.push(HashTarget {
                            problem_id: pid,
                            problem_title: pm
                                .map(|x| x.title.clone())
                                .unwrap_or_else(|| format!("Problem {}", pid)),
                            historical_hacks: pm.map(|x| x.historical_hacks).unwrap_or(0),
                            submission_id: sid,
                            language: m.language.clone(),
                            vuln_class,
                            score,
                            has_reserve,
                            matched_lines,
                            source_cache_path: format!("dataset/solutions_cache/{}/{}.cpp", pid, sid),
                            scanned_at: Utc::now().to_rfc3339(),
                        });
                    }
                }
            }
            local
        })
        .collect();

    let mut target_by_sid: HashMap<u64, HashTarget> = HashMap::new();
    for h in hits {
        target_by_sid.insert(h.submission_id, h);
    }
    let all_targets = flush_targets_atomic(&targets_path, &target_by_sid)?;
    print_summary(&all_targets, all_targets.len(), &targets_path);
    Ok(all_targets.len())
}

fn print_summary(all_targets: &[HashTarget], newly_added: usize, targets_path: &Path) {
    let mut by_class: BTreeMap<String, usize> = BTreeMap::new();
    for t in all_targets {
        *by_class.entry(t.vuln_class.clone()).or_insert(0) += 1;
    }
    println!(
        "[hash-scan] total {} hash target(s) (+{} new) saved -> {}",
        all_targets.len(),
        newly_added,
        targets_path.display()
    );
    for (k, v) in &by_class {
        println!("  class {:<28}: {}", k, v);
    }
    println!("Top targets:");
    for t in all_targets.iter().take(25) {
        println!(
            "  score={:<3} p{:<4} sub#{:<7} {:<26} reserve={} | {}",
            t.score,
            t.problem_id,
            t.submission_id,
            t.vuln_class,
            t.has_reserve,
            t.matched_lines.first().cloned().unwrap_or_default()
        );
    }
}
