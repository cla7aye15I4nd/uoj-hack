# uoj-hack

A workspace for **hacking** problems on [Universal Online Judge](https://uoj.ac)
(https://uoj.ac). "Hacking" here means the UOJ-native sense: for a problem whose
hack is enabled, you submit a test case (a single input) that exposes a **covert
error** in an otherwise-accepted solution. UOJ's hack pipeline:

1. Your input is checked by the problem's **validator**.
2. UOJ runs the problem's **standard solution** on it to get the expected output.
3. UOJ runs the **target submission** on it.
4. If the target's output differs from expected (or TLE/RE/MLE), the hack
   **succeeds** and the input is added to the problem's Extra Tests.

The standard test set is static and cannot catch every wrong solution; hacking
is how UOJ crowdsources the discovery of edge cases that standard tests miss.

## Why this matters

Standard OJ test cases are **static**. A solution can pass all of them and still
be wrong (a *covert* error). Hacking is the mechanism that turns community
scrutiny into new test cases, so it's both a fun game and a way to improve the
judge. This repo is a starting point for doing that systematically.

## Layout

```
uoj-hack/
├── README.md              # this file
├── cred.json              # UOJ credentials (chmod 600, do NOT commit)
├── problems/              # one dir per problem you're working on
│   └── 763_树哈希/         # example: tree hashing (see note.md)
│       ├── statement.md   # problem statement
│       ├── note.md        # hack guide / construction
│       ├── correct.cpp    # reference correct solution
│       ├── weak.cpp       # a solution with the bug you're exploiting
│       ├── hack.in        # the input that breaks weak.cpp
│       └── ...
├── tools/
│   ├── new_problem.sh     # scaffold a new problem dir
│   └── verify.sh          # run correct vs weak on hack.in, report diff
└── templates/             # reusable templates
    └── statement.md
```

## Quick start

### 1. Pick a problem

Look at the live hack feed to see what's currently being hacked:
<https://uoj.ac/hacks?status=1>

Problems with **many recent successful hacks** are good targets: they have
weak solutions that are easy to break. Problems with **no recent hacks** may
be harder (the weak solutions might be more robust, or the problem might not
be hack-enabled).

### 2. Scaffold a problem dir

```bash
./tools/new_problem.sh 763 树哈希
```

This creates `problems/763_树哈希/` with empty `correct.cpp`, `weak.cpp`,
`hack.in`, `note.md`, and `statement.md`.

### 3. Understand the problem and the bug

Read the problem statement. Identify:

- What does the **weak solution** do wrong? (wrong algorithm, off-by-one,
  overflow, fixed modulus, etc.)
- What input would expose that error?

Write your findings in `note.md`.

### 4. Write the correct and weak solutions

- `correct.cpp`: a correct solution (for reference and verification).
- `weak.cpp`: a solution with the bug you're exploiting (so you can verify your
  hack breaks it).

You can copy `weak.cpp` from an existing submission on UOJ (submissions are
public), or write your own.

### 5. Construct the hack

Write the input that breaks `weak.cpp` into `hack.in`.

### 6. Verify

```bash
./tools/verify.sh 763_树哈希
```

This compiles `correct.cpp` and `weak.cpp`, runs both on `hack.in`, and tells
you if the outputs differ. If they do, your hack works.

### 7. Submit to UOJ

```bash
python3 tools/uoj.py login                                    # creds from cred.json
python3 tools/uoj.py hack <submission_id> --input hack.in --wait 600
```

`tools/uoj.py` is a working UOJ web client (reverse-engineered, tested live):
login with CSRF token + HMAC-MD5 password, scrape the hack feed / AC
submissions / sources / statements, submit hacks, and poll for the verdict.
If it succeeds, UOJ adds your input to the problem's Extra Tests and
rejudges every submission of the problem.

## Current targets

| Problem | ID | Status |
|---------|----|--------|
| 树哈希 (tree hashing) | 763 | **✅ hacked**: hack #17334 vs sub #895872 → Success! (score 100→97, input in Extra Tests). Hack #17335 vs sub #895907 submitted (queued behind the mass rejudge). Inputs for #872670/#872074 generated & verified, submission pending rejudge. Wagner 8-tree collision on deterministic xorshift-sum hashes. See `problems/763_树哈希/note.md`. |
| 道路建设 (JOISC2021) | 614 | Recently hacked by others (2). Candidate. |
| 选圈圈 (APIO2018) | 415 | Recently hacked by others (3). Candidate. |
| 找寻者 (统一省选2026) | 1060 | Recently hacked by others (1). Candidate. |

## Tips

- **Start with problems that have many recent hacks.** They have weak solutions
  that are easy to break.
- **Understand the bug before constructing the input.** A hack that breaks the
  weak solution for the "wrong" reason (e.g., because your input is invalid)
  won't count.
- **Verify locally before submitting.** `verify.sh` is fast and catches most
  mistakes.
- **Don't reuse the sample input.** UOJ will reject it.
- **Respect the problem's constraints.** Your input must be valid (e.g., a
  tree must be connected and acyclic).

## Credentials

`cred.json` contains your UOJ username/password. It's `chmod 600` and should
**not** be committed. To use it programmatically, load it and pass it to the
UOJ API or a CLI tool.

## Rust CLI, Dataset Builder & Emulated Backend Environments

All workspace glue, UOJ client traffic, resumable dataset pulling, and parallel sandboxed evaluation are implemented in pure Rust (`Cargo.toml` + `src/`), paired with UOJ's real `testlib.h` and builtin checkers under `judger/`.

```bash
# Build the Rust binary
cargo build --release

# Pull all UOJ problems & hack records into dataset/ (resumable, polite)
./target/release/uoj-hack dataset --stage all --delay 0.45

# Self-verify all 5 emulated UOJ backend environments under envs/
./target/release/uoj-hack env-check

# Evaluate a candidate counterexample input or generator against a solution pool
./target/release/uoj-hack eval-env envs/79_general_matching --input hack.in
./target/release/uoj-hack eval-env envs/127_program_analysis --generator gen.cpp
```

See [`envs/README.md`](envs/README.md) for the **top-5 most-hacked UOJ emulated backend environments** (`#111`, `#151`, `#79` SPJ, `#127`, `#179` SPJ) and the pool-based differential open-hack task spec.

## References

- UOJ hack feed: <https://uoj.ac/hacks?status=1>
- UOJ problem list: <https://uoj.ac/problems>
- UOJ documentation: <https://vfleaking.github.io/uoj/>
- UOJ system source: <https://github.com/UniversalOJ/UOJ-System>
- UOJ-Bench (hacking benchmark): <https://github.com/hehezhou/UOJ-Bench>
