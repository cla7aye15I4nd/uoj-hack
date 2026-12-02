use anyhow::{Context, Result, bail};
use std::collections::HashSet;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::sync::Mutex;
use std::thread;
use std::time::{Duration, Instant};

use crate::eval;
use crate::hash_scan::HashTarget;
use crate::parse::ProblemRecord;
use crate::queue::{HackCandidate, LiveHackRecord, SkippedCandidate, read_jsonl};

fn find_or_create_env_dir(root: &Path, pid: u64) -> Result<PathBuf> {
    let envs_root = root.join("envs");
    fs::create_dir_all(&envs_root)?;
    let prefix = format!("{}_", pid);
    for ent in fs::read_dir(&envs_root)? {
        let p = ent?.path();
        if p.is_dir() {
            if let Some(name) = p.file_name().and_then(|s| s.to_str()) {
                if name.starts_with(&prefix) {
                    return Ok(p);
                }
            }
        }
    }
    let dir = envs_root.join(format!("{}_hash", pid));
    fs::create_dir_all(&dir)?;
    Ok(dir)
}

fn quick_compile_ok(src: &Path, scratch: &Path, tag: &str) -> bool {
    let out_bin = scratch.join(format!("{}.bin", tag));
    let mut ok = false;
    for std_flag in ["-std=c++20", "-std=c++17", "-std=c++14"] {
        if let Ok(st) = Command::new("g++")
            .arg("-O2")
            .arg("-DONLINE_JUDGE")
            .arg(std_flag)
            .arg(src)
            .arg("-o")
            .arg(&out_bin)
            .stdout(Stdio::null())
            .stderr(Stdio::null())
            .status()
        {
            if st.success() {
                ok = true;
                break;
            }
        }
    }
    let _ = fs::remove_file(&out_bin);
    ok
}

fn populate_solutions_from_cache(
    root: &Path,
    env_dir: &Path,
    pid: u64,
    target_sid: u64,
    scratch: &Path,
) -> Result<usize> {
    let sol_dir = env_dir.join("solutions");
    fs::create_dir_all(&sol_dir)?;
    let cache_dir = root.join(format!("dataset/solutions_cache/{}", pid));
    let mut copied = 0usize;

    let target_cache = cache_dir.join(format!("{}.cpp", target_sid));
    let target_dest = sol_dir.join(format!("{}.cpp", target_sid));
    if !target_dest.exists() && target_cache.exists() {
        if quick_compile_ok(&target_cache, scratch, "target_chk") {
            fs::copy(&target_cache, &target_dest)?;
            copied += 1;
        } else {
            bail!(
                "target cached solution {} fails GCC compile under -DONLINE_JUDGE",
                target_cache.display()
            );
        }
    }

    let existing_count = fs::read_dir(&sol_dir)?
        .filter_map(|e| e.ok())
        .filter(|e| e.path().extension().and_then(|s| s.to_str()) == Some("cpp"))
        .count();

    if existing_count < 8 && cache_dir.exists() {
        let mut peers: Vec<PathBuf> = fs::read_dir(&cache_dir)?
            .filter_map(|e| e.ok().map(|x| x.path()))
            .filter(|p| p.extension().and_then(|s| s.to_str()) == Some("cpp"))
            .collect();
        peers.sort();
        let mut total = existing_count;
        for peer in peers {
            if total >= 8 {
                break;
            }
            let Some(fname) = peer.file_name() else {
                continue;
            };
            let dest = sol_dir.join(fname);
            if dest.exists() {
                continue;
            }
            if quick_compile_ok(&peer, scratch, "peer_chk") {
                fs::copy(&peer, &dest)?;
                total += 1;
                copied += 1;
            }
        }
    }
    Ok(copied)
}

fn vuln_playbook(vuln_class: &str) -> &'static str {
    match vuln_class {
        "UNORDERED_MAP_UNSALTED" => {
            "Target uses unsalted std::unordered_map / unordered_set (std::hash<int/long long> is identity).\n\
             Strategy:\n\
             1) Inspect exact element types and any .reserve(X) / .max_load_factor(F) calls in the target solution.\n\
             2) Compile a tiny C++ probe in scratch dir with `g++ -O2 -std=c++17` to print the EXACT libstdc++ `mp.bucket_count()` P (either after `.reserve(X)` or along the growth sequence 13->29->59->127->257->541->1109->2357->5087->10211->21491->44789->91813->202409...).\n\
             3) Generate valid problem keys k * P (within problem constraints, < 0.7 * P distinct keys to avoid rehashing, and repeatedly query/insert tail keys P and 2*P) to cause O(N^2) hash-bucket chain traversal -> TLE (> time_limit) while clean O(N log N) solutions finish fast."
        }
        "PBDS_HASH_UNSALTED" => {
            "Target uses __gnu_pbds::gp_hash_table or cc_hash_table without custom hash.\n\
             Strategy:\n\
             1) Compile a tiny C++ probe in scratch dir printing internal size/collisions (powers of 2: 8, 16, 32, ..., 65536, 131072, 262144 for mask-based gp_hash_table!).\n\
             2) Feed multiples of 2^k (e.g. k * 131072 or k * 262144) within input bounds to trigger O(N^2) probing/chaining TLE!"
        }
        "ULL_NATURAL_STRING_HASH" => {
            "Target uses unsigned long long / uint64_t polynomial string/sequence rolling hash modulo 2^64.\n\
             Strategy:\n\
             1) Check if base is odd or even. For ANY odd base B: Thue-Morse strings A and B of length 2048 (or 4096) built recursively (`S_0 = \"a\"`, `T_0 = \"b\"`, `S_{k+1} = S_k + T_k`, `T_{k+1} = T_k + S_k`) satisfy hash(S_11) == hash(T_11) mod 2^64 for EVERY odd base (and 4096 works even against bases divisible by 2 once!).\n\
             2) Embed two Thue-Morse blocks into the problem input so the target falsely treats unequal strings/substrings as equal -> WA (`OUTPUT_DIFF` or `SPJ_FAIL`)!"
        }
        "SINGLE_MOD_POLY_HASH" => {
            "Target uses single-modulus polynomial rolling hash with hardcoded prime P (e.g. 1e9+7, 1e9+9, 998244353, 19260817) and fixed base B.\n\
             Strategy:\n\
             1) Read exact (B, P) and indexing direction (prefix/suffix, 0/1-based char mapping) from the target solution.\n\
             2) Write a fast C++ Birthday-Paradox solver (~20 lines in scratch dir) sampling random strings of length 16-32 (or target problem alphabet) hashing into an array/sort to find an exact hash collision H(s1) == H(s2) (mod P) with s1 != s2 in < 0.5s!\n\
             3) Embed (s1, s2) into a valid input triggering WA (`OUTPUT_DIFF` or `SPJ_FAIL`)."
        }
        "SMALL_MOD_OPEN_HASH_TABLE" => {
            "Target uses a custom open/chaining hash table modulo a fixed integer P.\n\
             Strategy:\n\
             Read exact P from target source and emit distinct valid keys congruent modulo P -> O(N^2) TLE."
        }
        "FIXED_XOR_ZOBRIST_HASH" => {
            "Target uses Zobrist/XOR random hashing with a hardcoded PRNG seed (`mt19937 rng(SEED)` or `srand(SEED)`).\n\
             Strategy:\n\
             Reconstruct the exact sequence of hashed random integers in a small C++ helper and find a colliding set / zero-XOR combination (meet-in-the-middle or Gaussian elimination over GF(2)) to break equality checks -> WA (`OUTPUT_DIFF` or `SPJ_FAIL`)."
        }
        _ => "Audit the target solution carefully for hash collisions, complexity blowup, integer overflow, or wrong edge cases.",
    }
}

fn build_pi_prompt(
    root: &Path,
    env_dir: &Path,
    pid: u64,
    sid: u64,
    vuln_class: &str,
    env_rel: &str,
    scratch: &Path,
) -> String {
    let env_ready = env_dir.join("val.cpp").exists()
        && env_dir.join("problem.conf").exists()
        && env_dir.join("samples").exists();

    let setup_step = if env_ready {
        format!(
            "STEP 1 — Check Existing Emulated Env (`{env_rel}`):\n\
             - `problem.conf`, `val.cpp`, and `samples/` already exist.\n\
             - Inspect `{env_rel}/solutions/` and verify all solutions compile; if there are fewer than 4 compiling solutions, run:\n\
               `./target/release/uoj-hack pull-solutions {pid} --out-dir {env_rel}/solutions --count 8 --max-pages 6 --delay 0.8 --only-hackable`\n\
               and delete any `.cpp` (EXCEPT `{sid}.cpp`, though remove if non-compiling) that fails `g++ -O2 -std=c++17 -DONLINE_JUDGE`.\n\
             - Run `./target/release/uoj-hack env-check {env_rel}` and make sure it passes."
        )
    } else {
        format!(
            "STEP 1 — Build Emulated UOJ Env (`{env_rel}`):\n\
             - Read `/home/moe/uoj-hack/dataset/problems/{pid}.json` to get title, statement_md, exact constraints, bounds, time_limit, memory_limit, checker type, and samples.\n\
             - If `samples` is empty or the problem needs unavailable external files/interactive/submit-answer format, STOP and explain why.\n\
             - Create `{env_rel}/problem.conf` with `problem_id {pid}`, `time_limit <sec>`, `memory_limit <mb>`, `use_builtin_checker <ncmp|wcmp|fcmp|rcmp6|rcmp9|custom>`, `checker_mode <unique|spj>`.\n\
             - Create `{env_rel}/val.cpp` using `#include \"testlib.h\"` (`registerValidation(argc, argv)`) strictly validating ALL input bounds & structure (including `inf.readEoln()`, `inf.readEof()`, no trailing spaces).\n\
             - If SPJ, create `{env_rel}/chk.cpp` using `#include \"testlib.h\"` (`registerTestlibCmd(argc, argv)`).\n\
             - Save samples as `{env_rel}/samples/sample1.in`, `{env_rel}/samples/sample1.out`, ... and 2-3 invalid tests as `{env_rel}/tests/invalid_1.in`, `invalid_2.in`.\n\
             - Ensure `{env_rel}/solutions/` has at least 4 compiling AC C++ solutions including `{sid}.cpp` (if needed, run `./target/release/uoj-hack pull-solutions {pid} --out-dir {env_rel}/solutions --count 8 --max-pages 6 --delay 0.8 --only-hackable` and delete any failing GCC 14).\n\
             - Run `./target/release/uoj-hack env-check {env_rel}` and iterate until `ENV PASSED`."
        )
    };

    format!(
        "You are an automated competitive-programming anti-hash exploit agent running inside `{root}`.\n\
         Your mission: locally construct and verify a valid hack input (or fast C++17 generator) that breaks UOJ submission `#{sid}` on problem `#{pid}` (`{vuln_class}`).\n\n\
         PATHS:\n\
         - Target vulnerable source: `{root}/{env_rel}/solutions/{sid}.cpp`\n\
         - Problem metadata & statement: `{root}/dataset/problems/{pid}.json`\n\
         - Emulated environment dir: `{root}/{env_rel}`\n\
         - Scratch directory: `{scratch}`\n\n\
         STRICT ISOLATION RULES:\n\
         1. ONLY create or edit files inside `{root}/{env_rel}/` and `{scratch}`.\n\
         2. NEVER modify `src/`, `results/`, `HACKS.md`, or any other `envs/*` directory.\n\
         3. NEVER run any `git` commands.\n\
         4. NEVER read `cred.json` or `.uoj_session.json`.\n\
         5. NEVER run `./target/release/uoj-hack hack` (live submission is handled by the parent cron).\n\n\
         {setup_step}\n\n\
         STEP 2 — Craft & Verify Anti-Hash Exploit (`{vuln_class}`):\n\
         {playbook}\n\n\
         STEP 3 — Differential Pool Verification & Output Saving:\n\
         - Test your candidate via:\n\
           `./target/release/uoj-hack eval-env {env_rel} --input <path> --json` (or `--generator <path> --json`).\n\
         - Verify ALL of:\n\
           1) `validator_ok == true` and `sample_reused == false`\n\
           2) `hack_triggered == true` and target `{sid}` is specifically broken (`TLE`, `RE`, `SPJ_FAIL`, or minority/wrong cluster in `OUTPUT_DIFF`).\n\
           3) For `TLE_DIVERGENCE`, tune the payload cleanly so `{sid}` exceeds `time_limit` while the fastest reference solution finishes in <= 25% of `time_limit`.\n\
           4) Double-check against `{pid}.json` constraints so live UOJ will NOT reject the input as `Invalid Data`!\n\
         - Save verified payload:\n\
           - If input size <= 32 KB: save to `{env_rel}/tests/hack_{sid}_wa.in` (or `_tle.in` / `_re.in`) with `language=\"plain:direct\"`.\n\
           - If input size > 32 KB: save fast self-contained C++17 generator (`ios::sync_with_stdio(false)`) to `{env_rel}/tests/gen_hack_{sid}_tle.cpp` (or `_wa.cpp`) with `language=\"C++17\"`.\n\
         - Check `{env_rel}/hack_candidates.jsonl`: if `{sid}` is not already recorded there, append EXACTLY one single-line JSON object:\n\
           {{\"problem_id\":{pid},\"env_dir\":\"{env_rel}\",\"submission_id\":{sid},\"payload_path\":\"<repo-relative path under {env_rel}/tests/...>\",\"language\":\"<plain:direct|C++17>\",\"trigger_kind\":\"<OUTPUT_DIFF|SPJ_FAIL|RE_DIVERGENCE|TLE_DIVERGENCE>\",\"summary\":\"<short root cause>\",\"created_at\":\"<ISO8601 UTC timestamp>\"}}\n\
         - Re-run `./target/release/uoj-hack env-check {env_rel}` to confirm exit code 0, remove `{scratch}`, and finish with a concise summary.",
        root = root.display(),
        env_rel = env_rel,
        pid = pid,
        sid = sid,
        vuln_class = vuln_class,
        scratch = scratch.display(),
        setup_step = setup_step,
        playbook = vuln_playbook(vuln_class),
    )
}

fn candidate_exists_for_sid(env_dir: &Path, sid: u64) -> bool {
    let p = env_dir.join("hack_candidates.jsonl");
    read_jsonl::<HackCandidate>(&p)
        .map(|v| v.iter().any(|c| c.submission_id == sid))
        .unwrap_or(false)
}

pub fn run_pi_hack(
    root: &Path,
    pid: u64,
    sid: u64,
    vuln_class: &str,
    model: &str,
    provider: &str,
    thinking: &str,
    timeout_secs: u64,
) -> Result<bool> {
    let env_dir = find_or_create_env_dir(root, pid)?;
    let env_rel = env_dir
        .strip_prefix(root)
        .unwrap_or(&env_dir)
        .to_string_lossy()
        .to_string();

    let scratch = PathBuf::from(format!("/tmp/pi_work_{}_{}", pid, sid));
    fs::create_dir_all(&scratch)?;

    let copied = populate_solutions_from_cache(root, &env_dir, pid, sid, &scratch)?;
    println!(
        "[pi-hack] p{} sub#{} ({}) -> env={} (populated {} cached solutions)",
        pid, sid, vuln_class, env_rel, copied
    );

    let prompt = build_pi_prompt(root, &env_dir, pid, sid, vuln_class, &env_rel, &scratch);
    let log_path = format!("/tmp/pi_hack_{}_{}.log", pid, sid);
    let log_file = fs::File::create(&log_path)?;
    let log_err = log_file.try_clone()?;

    let mut child = Command::new("/usr/bin/pi")
        .current_dir(root)
        .stdin(Stdio::null())
        .arg("--provider")
        .arg(provider)
        .arg("--model")
        .arg(model)
        .arg("--thinking")
        .arg(thinking)
        .arg("--mode")
        .arg("json")
        .arg("--no-session")
        .arg("--no-mcp")
        .arg("--no-extensions")
        .arg("--no-skills")
        .arg("--no-context-files")
        .arg("--approve")
        .arg("--tools")
        .arg("read,bash,edit,write")
        .arg("--print")
        .arg(&prompt)
        .stdout(Stdio::from(log_file))
        .stderr(Stdio::from(log_err))
        .spawn()
        .with_context(|| "spawning /usr/bin/pi")?;

    let start = Instant::now();
    let limit = Duration::from_secs(timeout_secs);
    let mut timed_out = false;
    let status = loop {
        if let Some(st) = child.try_wait()? {
            break Some(st);
        }
        if start.elapsed() >= limit {
            timed_out = true;
            let _ = child.kill();
            let _ = child.wait();
            break None;
        }
        thread::sleep(Duration::from_millis(500));
    };
    let _ = fs::remove_dir_all(&scratch);

    let found = candidate_exists_for_sid(&env_dir, sid);
    if env_dir.join("val.cpp").exists() && env_dir.join("problem.conf").exists() {
        if let Err(e) = eval::self_check_env(root, &env_dir) {
            eprintln!("[pi-hack] WARN env-check failed for {}: {}", env_rel, e);
        }
    }
    println!(
        "[pi-hack] DONE p{} sub#{} timed_out={} rc={:?} candidate_found={} log={}",
        pid,
        sid,
        timed_out,
        status.and_then(|s| s.code()),
        found,
        log_path
    );
    Ok(found)
}

fn problem_has_samples_or_env(root: &Path, pid: u64) -> bool {
    let prefix = format!("{}_", pid);
    if let Ok(ents) = fs::read_dir(root.join("envs")) {
        for e in ents.flatten() {
            let p = e.path();
            if p.is_dir()
                && p.file_name()
                    .and_then(|s| s.to_str())
                    .map(|n| n.starts_with(&prefix))
                    .unwrap_or(false)
                && p.join("val.cpp").exists()
            {
                return true;
            }
        }
    }
    let pfile = root.join(format!("dataset/problems/{}.json", pid));
    if let Ok(txt) = fs::read_to_string(&pfile) {
        if let Ok(rec) = serde_json::from_str::<ProblemRecord>(&txt) {
            return !rec.samples.is_empty() && !rec.statement_md.trim().is_empty();
        }
    }
    false
}

fn load_done_sids(root: &Path) -> Result<HashSet<u64>> {
    let live: Vec<LiveHackRecord> = read_jsonl(&root.join("results/live_hacks.jsonl"))?;
    let skipped: Vec<SkippedCandidate> = read_jsonl(&root.join("results/skipped_candidates.jsonl"))?;
    let mut done_sids: HashSet<u64> = live.iter().map(|r| r.submission_id).collect();
    for s in skipped {
        done_sids.insert(s.submission_id);
    }
    if let Ok(ents) = fs::read_dir(root.join("envs")) {
        for ent in ents.flatten() {
            let cp = ent.path().join("hack_candidates.jsonl");
            if cp.exists() {
                if let Ok(cands) = read_jsonl::<HackCandidate>(&cp) {
                    for c in cands {
                        done_sids.insert(c.submission_id);
                    }
                }
            }
        }
    }
    Ok(done_sids)
}

#[allow(clippy::too_many_arguments)]
pub fn run_pi_batch(
    root: &Path,
    workers: usize,
    max_targets: usize,
    model: &str,
    provider: &str,
    thinking: &str,
    timeout_secs: u64,
    skip_pids: &HashSet<u64>,
    poll_loop: bool,
) -> Result<()> {
    let targets_path = root.join("results/hash_targets.jsonl");
    let attempted_sids = Mutex::new(HashSet::<u64>::new());
    let active_pids = Mutex::new(HashSet::<u64>::new());
    let stats_mu = Mutex::new((0usize, 0usize)); // (processed, succeeded)
    let sample_ok_cache = Mutex::new(std::collections::HashMap::<u64, bool>::new());

    println!(
        "[pi-batch] starting {} {} ({}/{}) worker(s), max_targets={}, poll_loop={}...",
        workers, provider, model, thinking, max_targets, poll_loop
    );

    thread::scope(|s| {
        for wid in 0..workers.max(1) {
            let targets_path = &targets_path;
            let attempted_sids = &attempted_sids;
            let active_pids = &active_pids;
            let stats_mu = &stats_mu;
            let sample_ok_cache = &sample_ok_cache;
            s.spawn(move || {
                let mut idle_polls = 0usize;
                loop {
                    {
                        let st = stats_mu.lock().unwrap();
                        if st.0 >= max_targets {
                            break;
                        }
                    }

                    let picked = {
                        let done_sids = load_done_sids(root).unwrap_or_default();
                        let targets: Vec<HashTarget> = read_jsonl(targets_path).unwrap_or_default();
                        let mut att = attempted_sids.lock().unwrap();
                        let mut act = active_pids.lock().unwrap();
                        let mut scache = sample_ok_cache.lock().unwrap();

                        let mut chosen = None;
                        for t in targets {
                            if done_sids.contains(&t.submission_id)
                                || att.contains(&t.submission_id)
                                || skip_pids.contains(&t.problem_id)
                                || act.contains(&t.problem_id)
                            {
                                continue;
                            }
                            let has_samples = *scache
                                .entry(t.problem_id)
                                .or_insert_with(|| problem_has_samples_or_env(root, t.problem_id));
                            if !has_samples {
                                continue;
                            }
                            att.insert(t.submission_id);
                            act.insert(t.problem_id);
                            chosen = Some(t);
                            break;
                        }
                        chosen
                    };

                    let Some(t) = picked else {
                        if !poll_loop || idle_polls >= 12 {
                            break;
                        }
                        idle_polls += 1;
                        thread::sleep(Duration::from_secs(10));
                        continue;
                    };
                    idle_polls = 0;

                    println!(
                        "[pi-worker-{}] starting p{} sub#{} ({}, score={})",
                        wid, t.problem_id, t.submission_id, t.vuln_class, t.score
                    );
                    let res = run_pi_hack(
                        root,
                        t.problem_id,
                        t.submission_id,
                        &t.vuln_class,
                        model,
                        provider,
                        thinking,
                        timeout_secs,
                    );
                    {
                        let mut act = active_pids.lock().unwrap();
                        act.remove(&t.problem_id);
                    }
                    let ok = res.unwrap_or_else(|e| {
                        eprintln!(
                            "[pi-worker-{}] error on p{} sub#{}: {}",
                            wid, t.problem_id, t.submission_id, e
                        );
                        false
                    });
                    let mut st = stats_mu.lock().unwrap();
                    st.0 += 1;
                    if ok {
                        st.1 += 1;
                    }
                }
            });
        }
    });

    let (done, hits) = *stats_mu.lock().unwrap();
    let _ = crate::queue::render_hacks_md(root);
    println!(
        "[pi-batch] finished: processed={} succeeded={}",
        done, hits
    );
    Ok(())
}
