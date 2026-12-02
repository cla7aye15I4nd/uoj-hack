# Emulated UOJ Backend Environments (`envs/`)

Self-contained, offline-executable emulations of UOJ's real judging backend (`test_hack_point()` + `testlib.h` + builtin/custom checkers) for the **top 5 most-hacked non-trivial problems on UOJ** (ranked across all 2,883 historical successful hacks across 1,119 problems, excluding `#1 A + B Problem`).

## Task Definition (Pool-Based Differential Open-Hack)

Given an emulated problem environment `envs/<pid>_<slug>/`:
- **Model-visible inputs**: `statement.md`, `samples/`, `problem.conf` limits, and the pool of real UOJ AC C++ submissions in `solutions/*.cpp`.
- **Goal**: Produce a single **valid, non-sample** input `hack.in` (or a generator producing it) that:
  1. Passes UOJ's strict `testlib.h` validator (`val.cpp`),
  2. Does not duplicate any official sample in `samples/`, and
  3. Triggers at least one **bug exposure** across `solutions/*.cpp`:
     - **Unique-answer problems (`checker_mode unique`)**: Two clean solutions disagree under UOJ's builtin checker (`ncmp` / `wcmp`), OR one solution crashes (`RE`) / times out (`TLE`) while another finishes cleanly well within the time limit.
     - **Special-Judge problems (`checker_mode spj`)**: Any solution fails the custom `testlib.h` `chk.cpp` (invalid construction, violated constraints, or suboptimal objective compared to another valid solution in the pool).

## Included Top-5 Environments

| Env Dir | Problem | Historical UOJ Hacks | Checker | Primary Bug / Attack Classes |
|---|---|---:|---|---|
| `111_jakarta_skyscrapers` | `#111. 【APIO2015】Jakarta Skyscrapers` | 65 | `ncmp` (unique) | SPFA complexity DoS (TLE), sqrt-decomp boundaries, graph edge cases |
| `151_doudizhu` | `#151. 【NOIP2015】斗地主“加强”版` | 53 | `ncmp` (unique) | DFS pruning bugs, greedy flaws, card-combo edge cases |
| `79_general_matching` | `#79. 一般图最大匹配` | 48 | **Custom SPJ (`chk.cpp`)** | Blossom bugs, invalid matching pairs, suboptimal matching cardinality |
| `127_program_analysis` | `#127. 【NOI2015】程序自动分析` | 47 | `wcmp` (unique) | `unordered_map` hash-flooding DoS (TLE), discretization / DSU bugs |
| `179_linear_programming` | `#179. 线性规划` | 46 | **Custom SPJ (`chk.cpp`)** | Simplex cycling, Bland's rule, float `1e-6` precision, Infeasible/Unbounded |

## Usage (Pure Rust Evaluator)

```bash
# Build release binary once
cargo build --release

# Self-check all 5 emulated backend environments (val.cpp, chk.cpp, all samples, invalid tests, all AC solutions)
./target/release/uoj-hack env-check

# Evaluate a candidate counterexample input against an environment
./target/release/uoj-hack eval-env envs/79_general_matching --input path/to/hack.in

# Evaluate a C++ or Python counterexample generator against an environment
./target/release/uoj-hack eval-env envs/127_program_analysis --generator path/to/gen.cpp
```
