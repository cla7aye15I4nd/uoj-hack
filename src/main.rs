mod dataset;
mod eval;
mod hash_scan;
mod parse;
mod pi_worker;
mod queue;
mod task;
mod uoj;

use anyhow::{Context, Result};
use clap::{Parser, Subcommand};
use std::fs;
use std::path::{Path, PathBuf};
use std::time::Duration;

use crate::uoj::UojClient;

#[derive(Parser)]
#[command(
    name = "uoj-hack",
    version,
    about = "Rust UOJ client, dataset builder, and emulated UOJ backend differential-hack evaluator"
)]
struct Cli {
    /// Repository root directory (defaults to current working directory)
    #[arg(long, global = true)]
    root: Option<PathBuf>,

    #[command(subcommand)]
    cmd: Cmd,
}

#[derive(Subcommand)]
enum Cmd {
    /// Log in to uoj.ac (uses cred.json unless --username/--password provided)
    Login {
        #[arg(long)]
        username: Option<String>,
        #[arg(long)]
        password: Option<String>,
    },
    /// Show currently logged-in UOJ username
    Whoami,
    /// Fetch hack feed rows
    Feed {
        #[arg(long)]
        status: Option<u8>,
        #[arg(long)]
        hacker: Option<String>,
        #[arg(long)]
        owner: Option<String>,
        #[arg(long, default_value_t = 1)]
        pages: u32,
        #[arg(long)]
        json: bool,
    },
    /// Fetch one problem statement
    Problem {
        pid: u64,
        #[arg(long)]
        save: Option<PathBuf>,
    },
    /// List AC submissions for a problem
    Submissions {
        pid: u64,
        #[arg(long)]
        lang: Option<String>,
        #[arg(long, default_value_t = 1)]
        pages: u32,
        #[arg(long, default_value_t = 100)]
        min_score: u32,
        #[arg(long, default_value_t = 100)]
        max_score: u32,
        #[arg(long)]
        json: bool,
    },
    /// Fetch submission source code
    Source {
        sid: u64,
        #[arg(long)]
        out: Option<PathBuf>,
    },
    /// Download N distinct AC C++ submissions of a problem into a directory
    PullSolutions {
        pid: u64,
        #[arg(long)]
        out_dir: PathBuf,
        #[arg(long, default_value_t = 16)]
        count: usize,
        #[arg(long, default_value_t = 8)]
        max_pages: u32,
        #[arg(long, default_value_t = 0.45)]
        delay: f64,
        /// Skip submissions where live UOJ page has no hack form (hackable=false)
        #[arg(long)]
        only_hackable: bool,
    },
    /// Submit a hack against a live UOJ submission
    Hack {
        sid: u64,
        #[arg(long)]
        input: Option<PathBuf>,
        /// Language value for UOJ hack form (default: "plain:direct", or generator lang e.g. "C++17")
        #[arg(long, default_value = "plain:direct")]
        language: String,
        #[arg(long)]
        no_formatter: bool,
        /// Inspect available hack form languages/options without submitting
        #[arg(long)]
        inspect: bool,
    },
    /// Pull and build the UOJ problems + hacks dataset (resumable, polite)
    Dataset {
        #[arg(
            long,
            num_args = 1..,
            default_values_t = vec!["all".to_string()]
        )]
        stage: Vec<String>,
        #[arg(long, default_value_t = 0.45)]
        delay: f64,
        #[arg(long, default_value_t = 0)]
        limit: usize,
    },
    /// Evaluate a candidate hack input or generator against an emulated problem env (`envs/<dir>`)
    EvalEnv {
        env_dir: PathBuf,
        #[arg(long)]
        input: Option<PathBuf>,
        #[arg(long)]
        generator: Option<PathBuf>,
        #[arg(long)]
        allow_sample: bool,
        #[arg(long)]
        json: bool,
    },
    /// Run full self-verification of one or all emulated problem environments under `envs/`
    EnvCheck {
        /// Specific env dir (omit to check all directories under envs/)
        env_dir: Option<PathBuf>,
    },
    /// Verify a legacy `problems/<dir>` correct.cpp vs weak.cpp pair
    VerifyPair {
        problem_dir: PathBuf,
        #[arg(long, default_value = "hack.in")]
        input: PathBuf,
        #[arg(long, default_value = "weak.cpp")]
        weak: PathBuf,
    },
    /// Check whether a UOJ problem currently has no ongoing submissions or hacks
    ProblemIdle {
        pid: u64,
    },
    /// Build `results/problem_queue.jsonl` ordered by historical hacks descending
    InitQueue,
    /// Refresh pending hack verdicts and submit at most 1 queued candidate for an idle problem
    SubmitNext {
        #[arg(long)]
        dry_run: bool,
    },
    /// Render root `HACKS.md` summary from `results/` and `envs/*/hack_candidates.jsonl`
    RenderReport,
    /// Crawl recent global 100-pt C++ AC submissions across ALL UOJ problems and detect hash vulns
    CrawlAc {
        #[arg(long, default_value_t = 1)]
        start_page: u32,
        #[arg(long, default_value_t = 150)]
        max_pages: u32,
        #[arg(long, default_value_t = 4)]
        concurrency: usize,
        #[arg(long, default_value_t = 0.25)]
        delay: f64,
    },
    /// Offline rescan of all cached AC C++ files under `dataset/solutions_cache/`
    RescanCache,
    /// Scan top queued traditional problems and detect hackable AC C++ hash vulnerabilities
    ScanHash {
        #[arg(long, default_value_t = 0)]
        start_rank: usize,
        #[arg(long, default_value_t = 25)]
        limit_problems: usize,
        #[arg(long, default_value_t = 12)]
        sols_per_problem: usize,
        #[arg(long, default_value_t = 4)]
        concurrency: usize,
        #[arg(long, default_value_t = 0.25)]
        delay: f64,
    },
    /// Invoke `pi` with GLM to locally construct & verify a hack for a single target
    PiHack {
        pid: u64,
        sid: u64,
        #[arg(long)]
        vuln_class: String,
        #[arg(long, default_value = "glm-5.4")]
        model: String,
        #[arg(long, default_value = "zai-coding-cn")]
        provider: String,
        #[arg(long, default_value = "medium")]
        thinking: String,
        #[arg(long, default_value_t = 420)]
        timeout_secs: u64,
    },
    /// Dispatch parallel `pi` GLM workers over `results/hash_targets.jsonl`
    PiBatch {
        #[arg(long, default_value_t = 4)]
        workers: usize,
        #[arg(long, default_value_t = 12)]
        max_targets: usize,
        #[arg(long, default_value = "glm-5.4")]
        model: String,
        #[arg(long, default_value = "zai-coding-cn")]
        provider: String,
        #[arg(long, default_value = "medium")]
        thinking: String,
        #[arg(long, default_value_t = 420)]
        timeout_secs: u64,
        #[arg(long, default_value = "")]
        skip_pids: String,
        #[arg(long)]
        poll_loop: bool,
    },
}

fn find_root(explicit: Option<PathBuf>) -> PathBuf {
    if let Some(p) = explicit {
        return p;
    }
    let cwd = std::env::current_dir().unwrap_or_else(|_| PathBuf::from("."));
    if cwd.join("Cargo.toml").exists() {
        return cwd;
    }
    PathBuf::from(env!("CARGO_MANIFEST_DIR"))
}

fn resolve_path(root: &Path, p: &Path) -> PathBuf {
    if p.is_absolute() || p.exists() {
        p.to_path_buf()
    } else {
        root.join(p)
    }
}

fn main() -> Result<()> {
    let cli = Cli::parse();
    let root = find_root(cli.root);

    match cli.cmd {
        Cmd::Login { username, password } => {
            let mut c = UojClient::new(root)?;
            match (username, password) {
                (Some(u), Some(p)) => c.login(&u, &p)?,
                _ => c.login_from_cred_file()?,
            }
            println!("logged in as {}", c.username.as_deref().unwrap_or("?"));
        }
        Cmd::Whoami => {
            let mut c = UojClient::new(root)?;
            if !c.logged_in()? {
                eprintln!("not logged in");
                std::process::exit(1);
            }
            println!("{}", c.username.as_deref().unwrap_or("(session restored)"));
        }
        Cmd::Feed {
            status,
            hacker,
            owner,
            pages,
            json,
        } => {
            let mut c = UojClient::new(root)?;
            let rows = c.feed(
                status,
                hacker.as_deref(),
                owner.as_deref(),
                pages,
                Duration::from_millis(500),
            )?;
            for r in rows {
                if json {
                    println!("{}", serde_json::to_string(&r)?);
                } else {
                    println!(
                        "#{:>6} sub#{:<7} p{:<5} {:<10} by {}",
                        r.hack_id,
                        r.submission_id,
                        r.problem_id.map(|x| x.to_string()).unwrap_or_default(),
                        r.result.as_deref().unwrap_or(""),
                        r.hacker.as_deref().unwrap_or("?")
                    );
                }
            }
        }
        Cmd::Problem { pid, save } => {
            let mut c = UojClient::new(root)?;
            let info = c.fetch_problem(pid)?;
            let text = format!("# {}. {}\n\n{}\n", info.id, info.title, info.statement_md);
            if let Some(dir) = save {
                fs::create_dir_all(&dir)?;
                let out = dir.join("statement.md");
                fs::write(&out, &text)?;
                println!("saved {}", out.display());
            } else {
                println!("{}", text);
            }
        }
        Cmd::Submissions {
            pid,
            lang,
            pages,
            min_score,
            max_score,
            json,
        } => {
            let mut c = UojClient::new(root)?;
            let rows = c.submissions(
                pid,
                lang.as_deref(),
                pages,
                min_score,
                max_score,
                Duration::from_millis(500),
            )?;
            for r in rows {
                if json {
                    println!("{}", serde_json::to_string(&r)?);
                } else {
                    println!("#{}: {}", r.id, r.cells.join(" | "));
                }
            }
        }
        Cmd::Source { sid, out } => {
            let mut c = UojClient::new(root)?;
            let info = c.submission_source(sid)?;
            if let Some(p) = out {
                if let Some(par) = p.parent() {
                    fs::create_dir_all(par)?;
                }
                fs::write(&p, &info.source)?;
                println!(
                    "saved {} ({}, hackable={})",
                    p.display(),
                    info.language,
                    info.hackable
                );
            } else {
                println!("{}", info.source);
            }
        }
        Cmd::PullSolutions {
            pid,
            out_dir,
            count,
            max_pages,
            delay,
            only_hackable,
        } => {
            let mut c = UojClient::new(root.clone())?;
            let out = resolve_path(&root, &out_dir);
            fs::create_dir_all(&out)?;
            let d = Duration::from_secs_f64(delay.max(0.2));
            let rows = c.submissions(pid, None, max_pages, 100, 100, d)?;
            let mut saved = 0usize;
            let mut seen_authors = std::collections::HashSet::new();
            for row in rows {
                if saved >= count {
                    break;
                }
                // Filter to C++ submissions and diversify by submitter!
                let lang = row.cells.get(6).map(|s| s.as_str()).unwrap_or("");
                if !lang.to_lowercase().contains("c++") {
                    continue;
                }
                let author = row.cells.get(2).cloned().unwrap_or_default();
                if !author.is_empty() && !seen_authors.insert(author) {
                    continue;
                }
                let fpath = out.join(format!("{}.cpp", row.id));
                if fpath.exists() {
                    saved += 1;
                    continue;
                }
                match c.submission_source(row.id) {
                    Ok(src) => {
                        if only_hackable && !src.hackable {
                            println!("  skip #{} (not hackable)", row.id);
                        } else {
                            fs::write(&fpath, &src.source)?;
                            saved += 1;
                            println!("  saved #{}.cpp ({}, {} bytes)", row.id, src.language, src.source.len());
                        }
                    }
                    Err(e) => eprintln!("  [WARN] #{}: {}", row.id, e),
                }
                std::thread::sleep(d);
            }
            println!("[pull-solutions] problem #{}: saved {} C++ AC solutions -> {}", pid, saved, out.display());
        }
        Cmd::Hack {
            sid,
            input,
            language,
            no_formatter,
            inspect,
        } => {
            let mut c = UojClient::new(root)?;
            if inspect {
                let opts = c.inspect_hack_form(sid)?;
                for (k, v) in opts {
                    println!("{} => {}", k, v);
                }
            } else {
                let input = input.ok_or_else(|| anyhow::anyhow!("--input is required unless --inspect is set"))?;
                let data = fs::read_to_string(&input)?;
                let hid = c.submit_hack(sid, &data, &language, !no_formatter)?;
                println!("hack #{} submitted against submission #{} (lang={})", hid, sid, language);
            }
        }
        Cmd::Dataset {
            stage,
            delay,
            limit,
        } => {
            let mut c = UojClient::new(root.clone())?;
            let d = Duration::from_secs_f64(delay.max(0.2));
            let stages: Vec<String> = if stage.iter().any(|s| s == "all") {
                vec![
                    "problems_index".into(),
                    "problems".into(),
                    "hacks_success_index".into(),
                    "hacks_success".into(),
                    "merge".into(),
                ]
            } else {
                stage
            };
            for st in stages {
                match st.as_str() {
                    "problems_index" => {
                        dataset::stage_problems_index(&mut c, d)?;
                    }
                    "problems" => {
                        dataset::stage_problems(&mut c, d, limit)?;
                    }
                    "hacks_success_index" => {
                        dataset::stage_hacks_index(&mut c, Some(1), d)?;
                    }
                    "hacks_fail_index" => {
                        dataset::stage_hacks_index(&mut c, Some(2), d)?;
                    }
                    "hacks_all_index" => {
                        dataset::stage_hacks_index(&mut c, None, d)?;
                    }
                    "hacks_success" => {
                        dataset::stage_hacks_success_details(&mut c, d, limit)?;
                    }
                    "merge" | "analyze" => {
                        dataset::stage_merge_and_analyze(&root)?;
                    }
                    other => anyhow::bail!("unknown dataset stage: {}", other),
                }
            }
        }
        Cmd::EvalEnv {
            env_dir,
            input,
            generator,
            allow_sample,
            json,
        } => {
            let ed = resolve_path(&root, &env_dir);
            let rep = if let Some(gen_p) = generator {
                let gp = resolve_path(&root, &gen_p);
                eval::eval_pool_generator(&root, &ed, &gp)?
            } else if let Some(in_p) = input {
                let ip = resolve_path(&root, &in_p);
                let bytes = fs::read(&ip).with_context(|| format!("reading {}", ip.display()))?;
                eval::eval_pool_input(&root, &ed, &bytes, allow_sample)?
            } else {
                anyhow::bail!("pass either --input <file> or --generator <cpp|py>");
            };

            if json {
                println!("{}", serde_json::to_string_pretty(&rep)?);
            } else {
                println!(
                    "[eval-env] {} | valid={} | triggered={} ({}) | {}",
                    rep.env_dir, rep.validator_ok, rep.hack_triggered, rep.trigger_kind, rep.summary
                );
                if !rep.validator_ok {
                    println!("  validator: {}", rep.validator_msg);
                }
                for (cnt, prev) in &rep.output_clusters {
                    println!("  cluster x{}: {:?}", cnt, prev);
                }
            }
            if !rep.hack_triggered {
                std::process::exit(1);
            }
        }
        Cmd::EnvCheck { env_dir } => {
            if let Some(d) = env_dir {
                let ed = resolve_path(&root, &d);
                eval::self_check_env(&root, &ed)?;
            } else {
                let envs_root = root.join("envs");
                let mut dirs: Vec<PathBuf> = fs::read_dir(&envs_root)?
                    .filter_map(|e| e.ok().map(|x| x.path()))
                    .filter(|p| p.is_dir() && p.join("val.cpp").exists())
                    .collect();
                dirs.sort();
                if dirs.is_empty() {
                    anyhow::bail!("no emulated problem envs found under {}", envs_root.display());
                }
                for d in &dirs {
                    eval::self_check_env(&root, d)?;
                }
                println!("ALL {} EMULATED UOJ ENVS PASSED SELF-CHECK!", dirs.len());
            }
        }
        Cmd::VerifyPair {
            problem_dir,
            input,
            weak,
        } => {
            let pd = resolve_path(&root, &problem_dir);
            let ip = if input.is_absolute() || input.exists() {
                input
            } else {
                pd.join(input)
            };
            let wp = if weak.is_absolute() || weak.exists() {
                weak
            } else {
                pd.join(weak)
            };
            eval::eval_legacy_pair(&root, &pd, &ip, &wp)?;
        }
        Cmd::ProblemIdle { pid } => {
            let mut c = UojClient::new(root)?;
            let (idle, reason) = c.is_problem_idle(pid)?;
            println!("problem #{}: {}", pid, reason);
            if !idle {
                std::process::exit(1);
            }
        }
        Cmd::InitQueue => {
            queue::init_problem_queue(&root)?;
        }
        Cmd::SubmitNext { dry_run } => {
            let mut c = UojClient::new(root.clone())?;
            queue::submit_next(&root, &mut c, dry_run)?;
        }
        Cmd::RenderReport => {
            queue::render_hacks_md(&root)?;
            println!("rendered {}", root.join("HACKS.md").display());
        }
        Cmd::CrawlAc {
            start_page,
            max_pages,
            concurrency,
            delay,
        } => {
            let mut c = UojClient::new(root.clone())?;
            let d = Duration::from_secs_f64(delay.max(0.15));
            hash_scan::crawl_ac_global(&root, &mut c, start_page, max_pages, concurrency, d)?;
        }
        Cmd::RescanCache => {
            hash_scan::rescan_cache(&root)?;
        }
        Cmd::ScanHash {
            start_rank,
            limit_problems,
            sols_per_problem,
            concurrency,
            delay,
        } => {
            let mut c = UojClient::new(root.clone())?;
            let d = Duration::from_secs_f64(delay.max(0.15));
            hash_scan::scan_hash_targets(
                &root,
                &mut c,
                start_rank,
                limit_problems,
                sols_per_problem,
                concurrency,
                d,
            )?;
        }
        Cmd::PiHack {
            pid,
            sid,
            vuln_class,
            model,
            provider,
            thinking,
            timeout_secs,
        } => {
            let ok = pi_worker::run_pi_hack(
                &root,
                pid,
                sid,
                &vuln_class,
                &model,
                &provider,
                &thinking,
                timeout_secs,
            )?;
            if !ok {
                std::process::exit(1);
            }
        }
        Cmd::PiBatch {
            workers,
            max_targets,
            model,
            provider,
            thinking,
            timeout_secs,
            skip_pids,
            poll_loop,
        } => {
            let skips: std::collections::HashSet<u64> = skip_pids
                .split(',')
                .filter_map(|s| s.trim().parse::<u64>().ok())
                .collect();
            pi_worker::run_pi_batch(
                &root,
                workers,
                max_targets,
                &model,
                &provider,
                &thinking,
                timeout_secs,
                &skips,
                poll_loop,
            )?;
        }
    }
    Ok(())
}
