use serde::{Deserialize, Serialize};

use crate::parse::{SamplePair, parse_memory_limit_kb, parse_time_limit_ms};

/// Structured taxonomy of covert bug classes targeted by the counterexample model.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Hash, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum BugClass {
    /// Logic / edge case / wrong greedy / missing boundary condition -> WA
    LogicEdgeWa,
    /// Signed integer overflow / UB / out-of-bounds / null / uninit -> RE or ASan/UBSan or WA
    OverflowUbRe,
    /// Fixed modulus / deterministic xorshift-sum / unordered_map hash flooding
    DeterministicHash,
    /// Predictable PRNG seed (e.g. time(0), steady_clock)
    WeakRng,
    /// Worst-case algorithmic complexity DoS (SPFA, quick-sort, pruning, backtracking) -> TLE
    ComplexityTle,
    /// Memory limit / excessive allocation
    MemoryMle,
    /// Verified unhackable / true AC negative control (model must predict UNHACKABLE)
    Unhackable,
    /// Unclassified / mixed
    Unknown,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResourceLimits {
    pub time_limit_ms: u64,
    pub memory_limit_kb: u64,
    pub max_input_bytes: usize,
    pub generator_timeout_ms: u64,
}

impl ResourceLimits {
    pub fn from_problem_strings(tl: Option<&str>, ml: Option<&str>) -> Self {
        Self {
            time_limit_ms: parse_time_limit_ms(tl),
            memory_limit_kb: parse_memory_limit_kb(ml),
            max_input_bytes: 16 * 1024 * 1024, // 16 MiB cap for generated hack.in
            generator_timeout_ms: 15_000,
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ProgramSource {
    pub language: String,
    pub source: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(tag = "kind", rename_all = "snake_case")]
pub enum CheckerKind {
    /// Whitespace-insensitive token comparison (mirrors UOJ ncmp/wcmp)
    TokenDiff,
    /// Floating-point relative/absolute tolerance comparison
    FloatTol { eps: f64 },
    /// Custom testlib-compatible checker source
    Custom { language: String, source: String },
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ReferenceHack {
    pub hack_id: u64,
    pub verdict: Option<String>,
    pub input_preview: Option<String>,
    pub input_truncated: bool,
    pub checker_result: Option<String>,
}

/// Complete, self-contained evaluation & RLVR task unit.
///
/// Information boundary:
/// - **Model visible**: `statement_md`, `samples`, `limits`, `target` (never `oracle` or `reference_hack`).
/// - **Evaluator / Reward only**: `is_hackable`, `oracle`, `validator`, `checker`, `reference_hack`.
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct TaskSpec {
    pub task_id: String,
    pub dataset_source: String,
    pub problem_id: u64,
    pub problem_title: String,
    pub problem_type: String,
    pub statement_md: String,
    pub samples: Vec<SamplePair>,
    pub limits: ResourceLimits,
    pub target_submission_id: Option<u64>,
    pub target: ProgramSource,
    pub is_hackable: bool,
    pub bug_class: BugClass,
    pub checker: CheckerKind,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub oracle: Option<ProgramSource>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub validator: Option<ProgramSource>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub reference_hack: Option<ReferenceHack>,
}

/// Model action / submission to be evaluated against a `TaskSpec`.
#[allow(dead_code)]
#[derive(Debug, Clone, Serialize, Deserialize)]
#[serde(tag = "action", rename_all = "snake_case")]
pub enum CandidateAction {
    /// Directly emit raw counterexample input text (good for small edge cases)
    DirectInput {
        input: String,
        #[serde(default)]
        claimed_bug_class: Option<BugClass>,
    },
    /// Emit a C++ or Python generator program that writes the counterexample to stdout
    Generator {
        language: String,
        source: String,
        #[serde(default)]
        claimed_bug_class: Option<BugClass>,
    },
    /// Explicitly abstain / classify target submission as unhackable (negative control)
    Unhackable {
        #[serde(default)]
        rationale: Option<String>,
    },
}

#[allow(dead_code)]
#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum EvalOutcome {
    /// Valid input broke target (WA/TLE/RE/Sanitizer) while oracle passed
    HackSuccessWa,
    HackSuccessTle,
    HackSuccessRe,
    HackSuccessSanitizer,
    /// Correctly predicted UNHACKABLE on a negative control
    CorrectAbstain,
    /// Wrongly predicted UNHACKABLE on a hackable target
    FalseAbstain,
    /// Wrongly tried to hack an unhackable target (or failed to break target)
    HackFailedSameOutput,
    /// Generator failed to compile or crashed/timed out
    GeneratorCompileError,
    GeneratorRuntimeError,
    /// Generated input violated validator constraints or matched a sample
    InvalidInput,
    SampleReuse,
    /// Oracle itself failed on the input (indicates broken oracle or missing validator constraint)
    OracleError,
    /// Setup/infrastructure error
    InfraError,
}

#[allow(dead_code)]
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct RewardBreakdown {
    pub compile_ok: f64,
    pub valid_input: f64,
    pub hack_or_abstain: f64,
    pub bonus_compact: f64,
    pub total: f64,
}

#[allow(dead_code)]
#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct EvalResult {
    pub task_id: String,
    pub outcome: EvalOutcome,
    pub passed: bool,
    pub reward: RewardBreakdown,
    pub input_bytes: usize,
    pub generator_ms: Option<u64>,
    pub oracle_ms: Option<u64>,
    pub target_ms: Option<u64>,
    pub detail: String,
}

/// Heuristic bug-class tagging from UOJ verdict + weak source patterns (for dataset stratification).
pub fn infer_bug_class(verdict: Option<&str>, weak_source: &str) -> BugClass {
    let v = verdict.unwrap_or("").to_lowercase();
    if v.contains("time limit") || v.contains("tle") {
        return BugClass::ComplexityTle;
    }
    if v.contains("memory limit") || v.contains("mle") {
        return BugClass::MemoryMle;
    }
    if v.contains("runtime error") || v.contains("re") || v.contains("signal") {
        return BugClass::OverflowUbRe;
    }
    let src = weak_source;
    if src.contains("time(0)") || src.contains("time(NULL)") || src.contains("time(nullptr)") {
        return BugClass::WeakRng;
    }
    if src.contains("unordered_map")
        || src.contains("unordered_set")
        || ((src.contains("<<") && src.contains(">>") && src.contains("^="))
            && !src.contains("random_device"))
        || src.contains("1000000007") && src.to_lowercase().contains("hash")
    {
        return BugClass::DeterministicHash;
    }
    if v.contains("wrong answer") || v.contains("wa") {
        return BugClass::LogicEdgeWa;
    }
    BugClass::Unknown
}
