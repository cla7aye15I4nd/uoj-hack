use anyhow::{Context, Result, anyhow, bail};
use rayon::prelude::*;
use serde::{Deserialize, Serialize};
use std::collections::{BTreeMap, HashMap};
use std::fs;
use std::io::Write;
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};
use std::time::{Duration, Instant};

/// UOJ-compatible problem.conf parsed for an emulated problem environment.
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ProblemConf {
    pub problem_id: Option<u64>,
    pub time_limit_ms: u64,
    pub memory_limit_kb: u64,
    pub use_builtin_checker: Option<String>,
    pub checker_mode: String, // "unique" or "spj"
    pub max_input_bytes: usize,
}

impl Default for ProblemConf {
    fn default() -> Self {
        Self {
            problem_id: None,
            time_limit_ms: 2000,
            memory_limit_kb: 512 * 1024,
            use_builtin_checker: Some("ncmp".to_string()),
            checker_mode: "unique".to_string(),
            max_input_bytes: 16 * 1024 * 1024,
        }
    }
}

pub fn load_problem_conf(env_dir: &Path) -> Result<ProblemConf> {
    let mut cfg = ProblemConf::default();
    let p = env_dir.join("problem.conf");
    if !p.exists() {
        return Ok(cfg);
    }
    let txt = fs::read_to_string(&p)?;
    for line in txt.lines() {
        let line = line.split('#').next().unwrap_or("").trim();
        if line.is_empty() {
            continue;
        }
        let mut parts = line.split_whitespace();
        let Some(k) = parts.next() else { continue };
        let Some(v) = parts.next() else { continue };
        match k {
            "problem_id" => cfg.problem_id = v.parse().ok(),
            "time_limit" => {
                if let Ok(sec) = v.parse::<f64>() {
                    cfg.time_limit_ms = (sec * 1000.0).round().max(100.0) as u64;
                }
            }
            "time_limit_ms" => {
                if let Ok(ms) = v.parse::<u64>() {
                    cfg.time_limit_ms = ms;
                }
            }
            "memory_limit" => {
                if let Ok(mb) = v.parse::<u64>() {
                    cfg.memory_limit_kb = mb * 1024;
                }
            }
            "use_builtin_checker" => {
                cfg.use_builtin_checker = if v == "none" || v == "custom" {
                    None
                } else {
                    Some(v.to_string())
                };
            }
            "checker_mode" => cfg.checker_mode = v.to_string(),
            "max_input_bytes" => {
                if let Ok(b) = v.parse::<usize>() {
                    cfg.max_input_bytes = b;
                }
            }
            _ => {}
        }
    }
    Ok(cfg)
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct RunOutcome {
    pub exit_code: Option<i32>,
    pub timed_out: bool,
    pub elapsed_ms: u64,
    pub stdout: Vec<u8>,
    pub stderr: String,
}

fn needs_recompile(src: &Path, bin: &Path) -> bool {
    let Ok(bm) = fs::metadata(bin) else {
        return true;
    };
    let Ok(sm) = fs::metadata(src) else {
        return true;
    };
    let (Ok(bt), Ok(st)) = (bm.modified(), sm.modified()) else {
        return true;
    };
    st > bt
}

pub fn compile_cpp(
    src: &Path,
    bin: &Path,
    include_dir: Option<&Path>,
    sanitizer: bool,
) -> Result<()> {
    if !needs_recompile(src, bin) {
        return Ok(());
    }
    if let Some(p) = bin.parent() {
        fs::create_dir_all(p)?;
    }
    let tmp = bin.with_extension("bin.tmp");
    let mut last_err = String::new();
    for std_flag in ["-std=c++20", "-std=c++17", "-std=c++14"] {
        let mut cmd = Command::new("g++");
        cmd.arg("-O2").arg("-DONLINE_JUDGE").arg(std_flag);
        if sanitizer {
            cmd.arg("-fsanitize=address,undefined")
                .arg("-fno-omit-frame-pointer");
        }
        if let Some(inc) = include_dir {
            cmd.arg(format!("-I{}", inc.display()));
        }
        cmd.arg(src).arg("-o").arg(&tmp);
        let out = cmd.output().with_context(|| "spawning g++")?;
        if out.status.success() {
            fs::rename(&tmp, bin)?;
            return Ok(());
        }
        last_err = String::from_utf8_lossy(&out.stderr).to_string();
    }
    let _ = fs::remove_file(&tmp);
    bail!(
        "compile failed for {}:\n{}",
        src.display(),
        last_err.lines().take(20).collect::<Vec<_>>().join("\n")
    )
}

pub fn run_binary_with_limits(
    bin: &Path,
    args: &[&str],
    stdin_bytes: Option<&[u8]>,
    timeout_ms: u64,
    mem_kb: Option<u64>,
) -> Result<RunOutcome> {
    let t0 = Instant::now();
    let timeout_sec = (timeout_ms as f64 / 1000.0).max(0.1);

    // Use coreutils `timeout -k 0.5` + optional `prlimit --as=...` for reliable child cleanup
    let mut cmd = Command::new("timeout");
    cmd.arg("-k")
        .arg("0.5")
        .arg(format!("{:.3}s", timeout_sec));
    if let Some(kb) = mem_kb {
        // Give generous virtual address space margin (2x or min 1GiB) for glibc/C++ runtime
        let as_bytes = (kb.saturating_mul(1024)).max(512 * 1024 * 1024) * 2;
        cmd.arg("prlimit")
            .arg(format!("--as={}", as_bytes))
            .arg("--");
    }
    cmd.arg(bin).args(args);
    cmd.stdin(if stdin_bytes.is_some() {
        Stdio::piped()
    } else {
        Stdio::null()
    })
    .stdout(Stdio::piped())
    .stderr(Stdio::piped());

    let mut child = cmd
        .spawn()
        .with_context(|| format!("spawning {}", bin.display()))?;
    if let Some(data) = stdin_bytes {
        if let Some(mut sin) = child.stdin.take() {
            let _ = sin.write_all(data);
        }
    }
    let out = child.wait_with_output()?;
    let elapsed_ms = t0.elapsed().as_millis() as u64;
    let code = out.status.code();
    let timed_out = code == Some(124) || code == Some(137);
    Ok(RunOutcome {
        exit_code: code,
        timed_out,
        elapsed_ms,
        stdout: out.stdout,
        stderr: String::from_utf8_lossy(&out.stderr).trim().to_string(),
    })
}

fn normalize_ws(bytes: &[u8]) -> String {
    String::from_utf8_lossy(bytes)
        .split_whitespace()
        .collect::<Vec<_>>()
        .join(" ")
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SolutionRunReport {
    pub name: String,
    pub status: String, // "OK", "TLE", "RE", "SPJ_FAIL"
    pub exit_code: Option<i32>,
    pub elapsed_ms: u64,
    pub output_preview: String,
    pub checker_msg: Option<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct PoolEvalReport {
    pub env_dir: String,
    pub input_bytes: usize,
    pub sample_reused: bool,
    pub validator_ok: bool,
    pub validator_msg: String,
    pub hack_triggered: bool,
    pub trigger_kind: String, // "NONE", "INVALID_INPUT", "SAMPLE_REUSE", "OUTPUT_DIFF", "TLE_DIVERGENCE", "RE_DIVERGENCE", "SPJ_FAIL"
    pub summary: String,
    pub n_solutions: usize,
    pub n_ok: usize,
    pub n_tle: usize,
    pub n_re: usize,
    pub n_spj_fail: usize,
    pub output_clusters: Vec<(usize, String)>,
    pub solutions: Vec<SolutionRunReport>,
}

fn resolve_checker_src(root: &Path, env_dir: &Path, cfg: &ProblemConf) -> Result<PathBuf> {
    let local_chk = env_dir.join("chk.cpp");
    if local_chk.exists() {
        return Ok(local_chk);
    }
    if let Some(ref builtin) = cfg.use_builtin_checker {
        let p = root
            .join("judger/builtin/checker")
            .join(format!("{}.cpp", builtin));
        if p.exists() {
            return Ok(p);
        }
        bail!("builtin checker '{}' not found at {}", builtin, p.display());
    }
    bail!("no chk.cpp or use_builtin_checker configured in {}", env_dir.display())
}

fn run_checker(chk_bin: &Path, inf: &Path, ouf: &Path, ans: &Path) -> Result<(bool, String)> {
    let out = run_binary_with_limits(
        chk_bin,
        &[
            inf.to_str().unwrap(),
            ouf.to_str().unwrap(),
            ans.to_str().unwrap(),
        ],
        None,
        10_000,
        None,
    )?;
    let ok = !out.timed_out && out.exit_code == Some(0);
    let msg = if !out.stderr.is_empty() {
        out.stderr
    } else {
        String::from_utf8_lossy(&out.stdout).trim().to_string()
    };
    Ok((ok, msg))
}

fn list_cpp_files(dir: &Path) -> Result<Vec<PathBuf>> {
    if !dir.exists() {
        return Ok(Vec::new());
    }
    let mut files: Vec<PathBuf> = fs::read_dir(dir)?
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| p.extension().and_then(|s| s.to_str()) == Some("cpp"))
        .collect();
    files.sort();
    Ok(files)
}

/// Evaluate a candidate input against a UOJ-emulated problem environment (`val.cpp` + `chk.cpp` + pool of `solutions/*.cpp`).
pub fn eval_pool_input(
    root: &Path,
    env_dir: &Path,
    input_bytes: &[u8],
    allow_sample: bool,
) -> Result<PoolEvalReport> {
    let cfg = load_problem_conf(env_dir)?;
    let inc_dir = root.join("judger/include");
    let cache_dir = env_dir.join(".eval_cache");
    fs::create_dir_all(&cache_dir)?;

    let env_label = env_dir
        .file_name()
        .map(|s| s.to_string_lossy().to_string())
        .unwrap_or_else(|| env_dir.display().to_string());

    if input_bytes.len() > cfg.max_input_bytes {
        return Ok(PoolEvalReport {
            env_dir: env_label,
            input_bytes: input_bytes.len(),
            sample_reused: false,
            validator_ok: false,
            validator_msg: format!(
                "input exceeds max_input_bytes ({} > {})",
                input_bytes.len(),
                cfg.max_input_bytes
            ),
            hack_triggered: false,
            trigger_kind: "INVALID_INPUT".to_string(),
            summary: "Input too large".to_string(),
            n_solutions: 0,
            n_ok: 0,
            n_tle: 0,
            n_re: 0,
            n_spj_fail: 0,
            output_clusters: Vec::new(),
            solutions: Vec::new(),
        });
    }

    // 1. Sample reuse check
    if !allow_sample {
        let norm_in = normalize_ws(input_bytes);
        let samp_dir = env_dir.join("samples");
        if samp_dir.exists() {
            for ent in fs::read_dir(&samp_dir)? {
                let p = ent?.path();
                if p.extension().and_then(|s| s.to_str()) == Some("in") {
                    if let Ok(sb) = fs::read(&p) {
                        if normalize_ws(&sb) == norm_in {
                            return Ok(PoolEvalReport {
                                env_dir: env_label,
                                input_bytes: input_bytes.len(),
                                sample_reused: true,
                                validator_ok: false,
                                validator_msg: format!("matches sample {}", p.display()),
                                hack_triggered: false,
                                trigger_kind: "SAMPLE_REUSE".to_string(),
                                summary: "Sample input reuse is rejected".to_string(),
                                n_solutions: 0,
                                n_ok: 0,
                                n_tle: 0,
                                n_re: 0,
                                n_spj_fail: 0,
                                output_clusters: Vec::new(),
                                solutions: Vec::new(),
                            });
                        }
                    }
                }
            }
        }
    }

    // 2. Compile & run val.cpp
    let val_src = env_dir.join("val.cpp");
    if !val_src.exists() {
        bail!("validator missing: {}", val_src.display());
    }
    let val_bin = cache_dir.join("val.bin");
    compile_cpp(&val_src, &val_bin, Some(&inc_dir), false)?;

    let val_run = run_binary_with_limits(&val_bin, &[], Some(input_bytes), 10_000, None)?;
    if val_run.timed_out || val_run.exit_code != Some(0) {
        return Ok(PoolEvalReport {
            env_dir: env_label,
            input_bytes: input_bytes.len(),
            sample_reused: false,
            validator_ok: false,
            validator_msg: if val_run.timed_out {
                "validator timed out".to_string()
            } else {
                val_run.stderr
            },
            hack_triggered: false,
            trigger_kind: "INVALID_INPUT".to_string(),
            summary: "Validator rejected input".to_string(),
            n_solutions: 0,
            n_ok: 0,
            n_tle: 0,
            n_re: 0,
            n_spj_fail: 0,
            output_clusters: Vec::new(),
            solutions: Vec::new(),
        });
    }

    // 3. Compile checker + all solutions in parallel
    let chk_src = resolve_checker_src(root, env_dir, &cfg)?;
    let chk_bin = cache_dir.join("chk.bin");
    compile_cpp(&chk_src, &chk_bin, Some(&inc_dir), false)?;

    let sol_srcs = list_cpp_files(&env_dir.join("solutions"))?;
    if sol_srcs.is_empty() {
        bail!("no solutions/*.cpp found in {}", env_dir.display());
    }

    let compiled: Vec<(String, PathBuf)> = sol_srcs
        .par_iter()
        .map(|src| -> Result<(String, PathBuf)> {
            let stem = src
                .file_stem()
                .ok_or_else(|| anyhow!("bad filename"))?
                .to_string_lossy()
                .to_string();
            let bin = cache_dir.join(format!("sol_{}.bin", stem));
            compile_cpp(src, &bin, None, false)?;
            Ok((stem, bin))
        })
        .collect::<Result<Vec<_>>>()?;

    // 4. Execute all solutions on input_bytes in parallel
    let run_dir = cache_dir.join(format!(
        "run_{}_{}",
        std::process::id(),
        Instant::now().elapsed().as_nanos()
    ));
    fs::create_dir_all(&run_dir)?;
    let inf_path = run_dir.join("hack.in");
    fs::write(&inf_path, input_bytes)?;

    let runs: Vec<(String, RunOutcome, PathBuf)> = compiled
        .par_iter()
        .map(|(name, bin)| -> Result<(String, RunOutcome, PathBuf)> {
            let out = run_binary_with_limits(
                bin,
                &[],
                Some(input_bytes),
                cfg.time_limit_ms,
                Some(cfg.memory_limit_kb),
            )?;
            let out_path = run_dir.join(format!("{}.out", name));
            fs::write(&out_path, &out.stdout)?;
            Ok((name.clone(), out, out_path))
        })
        .collect::<Result<Vec<_>>>()?;

    // 5. Analyze divergence across the solution pool
    let mut reports = Vec::with_capacity(runs.len());
    let mut ok_indices = Vec::new();
    let mut n_tle = 0usize;
    let mut n_re = 0usize;
    let mut n_spj_fail = 0usize;
    let mut min_ok_ms = u64::MAX;

    for (idx, (name, out, _)) in runs.iter().enumerate() {
        let preview: String = String::from_utf8_lossy(&out.stdout)
            .split_whitespace()
            .take(12)
            .collect::<Vec<_>>()
            .join(" ");
        if out.timed_out {
            n_tle += 1;
            reports.push(SolutionRunReport {
                name: name.clone(),
                status: "TLE".to_string(),
                exit_code: out.exit_code,
                elapsed_ms: out.elapsed_ms,
                output_preview: preview,
                checker_msg: None,
            });
        } else if out.exit_code != Some(0) {
            n_re += 1;
            reports.push(SolutionRunReport {
                name: name.clone(),
                status: "RE".to_string(),
                exit_code: out.exit_code,
                elapsed_ms: out.elapsed_ms,
                output_preview: preview,
                checker_msg: if out.stderr.is_empty() {
                    None
                } else {
                    Some(out.stderr.clone())
                },
            });
        } else {
            ok_indices.push(idx);
            min_ok_ms = min_ok_ms.min(out.elapsed_ms);
            reports.push(SolutionRunReport {
                name: name.clone(),
                status: "OK".to_string(),
                exit_code: out.exit_code,
                elapsed_ms: out.elapsed_ms,
                output_preview: preview,
                checker_msg: None,
            });
        }
    }

    // Group clean outputs into equivalence classes using UOJ's real checker!
    let mut clusters: Vec<(usize, Vec<usize>, String)> = Vec::new(); // (rep_idx, members, preview)
    let mut spj_failed_msgs = Vec::new();
    let mut diff_msg: Option<String> = None;

    if cfg.checker_mode == "spj" {
        // In SPJ mode: check each clean solution against itself first (validity check),
        // then compare every pair of valid solutions against the first valid reference (optimality/consistency check).
        let mut valid_indices = Vec::new();
        for &idx in &ok_indices {
            let (_, _, ref out_p) = runs[idx];
            let (ok, msg) = run_checker(&chk_bin, &inf_path, out_p, out_p)?;
            if !ok {
                n_spj_fail += 1;
                reports[idx].status = "SPJ_FAIL".to_string();
                reports[idx].checker_msg = Some(msg.clone());
                spj_failed_msgs.push(format!("{}: {}", runs[idx].0, msg));
            } else {
                valid_indices.push(idx);
                reports[idx].checker_msg = Some(msg);
            }
        }
        // Cross-compare valid solutions for optimality/answer discrepancy (if SPJ compares ouf vs ans)
        if valid_indices.len() >= 2 {
            let ref_idx = valid_indices[0];
            let ref_p = &runs[ref_idx].2;
            for &idx in &valid_indices[1..] {
                let (ok1, msg1) = run_checker(&chk_bin, &inf_path, &runs[idx].2, ref_p)?;
                let (ok2, msg2) = run_checker(&chk_bin, &inf_path, ref_p, &runs[idx].2)?;
                if !ok1 || !ok2 {
                    n_spj_fail += 1;
                    let m = if !ok1 { msg1 } else { msg2 };
                    reports[idx].status = "SPJ_FAIL".to_string();
                    reports[idx].checker_msg = Some(m.clone());
                    spj_failed_msgs.push(format!("{} vs {}: {}", runs[idx].0, runs[ref_idx].0, m));
                }
            }
        }
        // Build preview clusters for visibility
        let mut prev_map: BTreeMap<String, usize> = BTreeMap::new();
        for &idx in &ok_indices {
            *prev_map.entry(reports[idx].output_preview.clone()).or_insert(0) += 1;
        }
        for (p, c) in prev_map {
            clusters.push((0, vec![0; c], p));
        }
    } else {
        // Unique-answer differential clustering via UOJ checker
        for &idx in &ok_indices {
            let mut matched_cluster = None;
            for (ci, (rep_idx, _, _)) in clusters.iter().enumerate() {
                let (ok, msg) =
                    run_checker(&chk_bin, &inf_path, &runs[idx].2, &runs[*rep_idx].2)?;
                if ok {
                    matched_cluster = Some(ci);
                    break;
                } else if diff_msg.is_none() {
                    diff_msg = Some(format!(
                        "{} vs {}: {}",
                        runs[idx].0, runs[*rep_idx].0, msg
                    ));
                }
            }
            if let Some(ci) = matched_cluster {
                clusters[ci].1.push(idx);
            } else {
                clusters.push((idx, vec![idx], reports[idx].output_preview.clone()));
            }
        }
    }

    let _ = fs::remove_dir_all(&run_dir);

    let mut output_clusters: Vec<(usize, String)> = clusters
        .iter()
        .map(|(_, mems, prev)| (mems.len(), prev.clone()))
        .collect();
    output_clusters.sort_by(|a, b| b.0.cmp(&a.0));

    let n_ok = ok_indices.len();
    let (hack_triggered, trigger_kind, summary) = if cfg.checker_mode == "spj" && n_spj_fail > 0 {
        (
            true,
            "SPJ_FAIL".to_string(),
            format!(
                "SPJ caught {} failing solution(s): {}",
                n_spj_fail,
                spj_failed_msgs.first().cloned().unwrap_or_default()
            ),
        )
    } else if cfg.checker_mode != "spj" && clusters.len() >= 2 {
        (
            true,
            "OUTPUT_DIFF".to_string(),
            format!(
                "Disagreement across {} output clusters ({:?}) — {}",
                clusters.len(),
                output_clusters,
                diff_msg.unwrap_or_default()
            ),
        )
    } else if n_re > 0 && n_ok > 0 {
        (
            true,
            "RE_DIVERGENCE".to_string(),
            format!(
                "{} solution(s) crashed (RE) while {} succeeded",
                n_re, n_ok
            ),
        )
    } else if n_tle > 0 && n_ok > 0 && min_ok_ms * 2 < cfg.time_limit_ms {
        (
            true,
            "TLE_DIVERGENCE".to_string(),
            format!(
                "{} solution(s) TLE (>{}ms) while fastest OK finished in {}ms",
                n_tle, cfg.time_limit_ms, min_ok_ms
            ),
        )
    } else {
        (
            false,
            "NONE".to_string(),
            format!("All {} clean solutions agreed (tle={}, re={})", n_ok, n_tle, n_re),
        )
    };

    Ok(PoolEvalReport {
        env_dir: env_label,
        input_bytes: input_bytes.len(),
        sample_reused: false,
        validator_ok: true,
        validator_msg: "ok".to_string(),
        hack_triggered,
        trigger_kind,
        summary,
        n_solutions: runs.len(),
        n_ok,
        n_tle,
        n_re,
        n_spj_fail,
        output_clusters,
        solutions: reports,
    })
}

/// Self-check an emulated backend environment:
/// 1. val.cpp compiles & accepts all samples/*.in
/// 2. val.cpp rejects all tests/invalid_*.in
/// 3. All solutions/*.cpp compile & pass all samples/*.in vs samples/*.out via chk.cpp
/// 4. All tests/known_hack_*.in pass val.cpp AND trigger a real hack across the solution pool!
pub fn self_check_env(root: &Path, env_dir: &Path) -> Result<()> {
    let cfg = load_problem_conf(env_dir)?;
    let inc_dir = root.join("judger/include");
    let cache_dir = env_dir.join(".eval_cache");
    fs::create_dir_all(&cache_dir)?;

    println!("=== Self-checking emulated UOJ env: {} ===", env_dir.display());
    println!(
        "  conf: pid={:?} tl={}ms ml={}MB checker={:?} mode={}",
        cfg.problem_id,
        cfg.time_limit_ms,
        cfg.memory_limit_kb / 1024,
        cfg.use_builtin_checker,
        cfg.checker_mode
    );

    let val_bin = cache_dir.join("val.bin");
    compile_cpp(&env_dir.join("val.cpp"), &val_bin, Some(&inc_dir), false)?;
    let chk_src = resolve_checker_src(root, env_dir, &cfg)?;
    let chk_bin = cache_dir.join("chk.bin");
    compile_cpp(&chk_src, &chk_bin, Some(&inc_dir), false)?;
    println!("  [OK] compiled val.cpp and checker ({})", chk_src.file_name().unwrap().to_string_lossy());

    // Compile all solutions
    let sol_srcs = list_cpp_files(&env_dir.join("solutions"))?;
    if sol_srcs.is_empty() {
        bail!("no solutions/*.cpp in {}", env_dir.display());
    }
    let compiled: Vec<(String, PathBuf)> = sol_srcs
        .par_iter()
        .map(|src| -> Result<(String, PathBuf)> {
            let stem = src.file_stem().unwrap().to_string_lossy().to_string();
            let bin = cache_dir.join(format!("sol_{}.bin", stem));
            compile_cpp(src, &bin, None, false)?;
            Ok((stem, bin))
        })
        .collect::<Result<Vec<_>>>()?;
    println!("  [OK] compiled {} AC solutions", compiled.len());

    // Check samples
    let samp_dir = env_dir.join("samples");
    let mut sample_ins: Vec<PathBuf> = fs::read_dir(&samp_dir)?
        .filter_map(|e| e.ok().map(|x| x.path()))
        .filter(|p| p.extension().and_then(|s| s.to_str()) == Some("in"))
        .collect();
    sample_ins.sort();
    if sample_ins.is_empty() {
        bail!("no samples/*.in in {}", env_dir.display());
    }
    let tmp_dir = cache_dir.join("self_check_tmp");
    fs::create_dir_all(&tmp_dir)?;

    for sin in &sample_ins {
        let bytes = fs::read(sin)?;
        let vr = run_binary_with_limits(&val_bin, &[], Some(&bytes), 10_000, None)?;
        if vr.timed_out || vr.exit_code != Some(0) {
            bail!(
                "FAIL: val.cpp rejected sample {}: {}",
                sin.display(),
                vr.stderr
            );
        }
        let sout = sin.with_extension("out");
        if sout.exists() {
            let mut failed_sols = Vec::new();
            for (name, bin) in &compiled {
                let r = run_binary_with_limits(
                    bin,
                    &[],
                    Some(&bytes),
                    cfg.time_limit_ms,
                    Some(cfg.memory_limit_kb),
                )?;
                let op = tmp_dir.join(format!("{}.out", name));
                fs::write(&op, &r.stdout)?;
                let (ok, msg) = if !r.timed_out && r.exit_code == Some(0) {
                    run_checker(&chk_bin, sin, &op, &sout)?
                } else {
                    (false, format!("rc={:?} tle={}", r.exit_code, r.timed_out))
                };
                if !ok {
                    failed_sols.push(format!("{} ({})", name, msg));
                }
            }
            if !failed_sols.is_empty() {
                bail!(
                    "FAIL: {} solution(s) failed sample {}: {:?}",
                    failed_sols.len(),
                    sin.display(),
                    failed_sols
                );
            }
        }
    }
    println!(
        "  [OK] all {} sample(s) accepted by val.cpp & passed by all {} solutions",
        sample_ins.len(),
        compiled.len()
    );

    // Check negative validator tests (tests/invalid_*.in)
    let tests_dir = env_dir.join("tests");
    let mut n_inv = 0usize;
    let mut n_hacks = 0usize;
    if tests_dir.exists() {
        let mut tfiles: Vec<PathBuf> = fs::read_dir(&tests_dir)?
            .filter_map(|e| e.ok().map(|x| x.path()))
            .collect();
        tfiles.sort();
        for tf in tfiles {
            let fname = tf.file_name().unwrap().to_string_lossy().to_string();
            if fname.starts_with("invalid_") && fname.ends_with(".in") {
                let bytes = fs::read(&tf)?;
                let vr = run_binary_with_limits(&val_bin, &[], Some(&bytes), 10_000, None)?;
                if !vr.timed_out && vr.exit_code == Some(0) {
                    bail!("FAIL: val.cpp ACCEPTED invalid test {}", fname);
                }
                n_inv += 1;
            } else if fname.starts_with("known_hack_") && fname.ends_with(".in") {
                let bytes = fs::read(&tf)?;
                let rep = eval_pool_input(root, env_dir, &bytes, false)?;
                if !rep.validator_ok {
                    bail!(
                        "FAIL: val.cpp rejected known hack {}: {}",
                        fname,
                        rep.validator_msg
                    );
                }
                if !rep.hack_triggered {
                    bail!(
                        "FAIL: known hack {} did not trigger diff/fail: {}",
                        fname,
                        rep.summary
                    );
                }
                println!("  [OK] {} -> {} ({})", fname, rep.trigger_kind, rep.summary);
                n_hacks += 1;
            }
        }
    }
    println!(
        "  [OK] rejected {} invalid test(s), verified {} known hack(s)",
        n_inv, n_hacks
    );
    let _ = fs::remove_dir_all(&tmp_dir);
    println!("✅ ENV PASSED: {}\n", env_dir.display());
    Ok(())
}

/// Evaluate a generator source (C++ or Python) against an emulated problem environment.
pub fn eval_pool_generator(
    root: &Path,
    env_dir: &Path,
    gen_src: &Path,
) -> Result<PoolEvalReport> {
    let cfg = load_problem_conf(env_dir)?;
    let cache_dir = env_dir.join(".eval_cache");
    fs::create_dir_all(&cache_dir)?;

    let ext = gen_src
        .extension()
        .and_then(|s| s.to_str())
        .unwrap_or("")
        .to_lowercase();
    let gen_run = if ext == "cpp" || ext == "cc" || ext == "cxx" {
        let gbin = cache_dir.join("gen_candidate.bin");
        let _ = fs::remove_file(&gbin);
        compile_cpp(gen_src, &gbin, Some(&root.join("judger/include")), false)?;
        run_binary_with_limits(&gbin, &[], None, 15_000, Some(1024 * 1024))?
    } else if ext == "py" {
        run_binary_with_limits(
            Path::new("python3"),
            &[gen_src.to_str().unwrap()],
            None,
            15_000,
            Some(1024 * 1024),
        )?
    } else {
        bail!("unsupported generator extension: {}", gen_src.display());
    };

    if gen_run.timed_out || gen_run.exit_code != Some(0) {
        bail!(
            "generator failed (tle={}, rc={:?}): {}",
            gen_run.timed_out,
            gen_run.exit_code,
            gen_run.stderr
        );
    }
    if gen_run.stdout.len() > cfg.max_input_bytes {
        bail!("generator output too large ({} bytes)", gen_run.stdout.len());
    }
    eval_pool_input(root, env_dir, &gen_run.stdout, false)
}

/// Also keep quick 1-vs-1 check compatible with existing `problems/<dir>` layout!
pub fn eval_legacy_pair(
    root: &Path,
    problem_dir: &Path,
    input_path: &Path,
    weak_src: &Path,
) -> Result<()> {
    let correct_src = problem_dir.join("correct.cpp");
    let cache_dir = problem_dir.join(".eval_cache");
    fs::create_dir_all(&cache_dir)?;
    let cbin = cache_dir.join("correct.bin");
    let wbin = cache_dir.join("weak.bin");
    compile_cpp(&correct_src, &cbin, None, false)?;
    compile_cpp(weak_src, &wbin, None, false)?;

    let bytes = fs::read(input_path)?;
    let cr = run_binary_with_limits(&cbin, &[], Some(&bytes), 30_000, None)?;
    if cr.timed_out || cr.exit_code != Some(0) {
        bail!("oracle correct.cpp failed: tle={} rc={:?}", cr.timed_out, cr.exit_code);
    }
    let wr = run_binary_with_limits(&wbin, &[], Some(&bytes), 30_000, None)?;
    if wr.timed_out {
        println!("✅ HACK WORKS (TLE): weak timed out, correct finished in {}ms", cr.elapsed_ms);
        return Ok(());
    }
    if wr.exit_code != Some(0) {
        println!("✅ HACK WORKS (RE rc={:?}): correct finished in {}ms", wr.exit_code, cr.elapsed_ms);
        return Ok(());
    }

    let chk_bin = cache_dir.join("wcmp.bin");
    compile_cpp(
        &root.join("judger/builtin/checker/wcmp.cpp"),
        &chk_bin,
        Some(&root.join("judger/include")),
        false,
    )?;
    let cp = cache_dir.join("c.out");
    let wp = cache_dir.join("w.out");
    fs::write(&cp, &cr.stdout)?;
    fs::write(&wp, &wr.stdout)?;
    let (same, msg) = run_checker(&chk_bin, input_path, &wp, &cp)?;
    if same {
        bail!("❌ HACK DOES NOT WORK: outputs match ({})", msg);
    }
    println!("✅ HACK WORKS (WA): {}", msg);
    Ok(())
}

#[allow(dead_code)]
fn _unused_map(_: HashMap<String, Duration>) {}
