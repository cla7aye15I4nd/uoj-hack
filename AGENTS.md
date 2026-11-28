# AGENTS.md — UOJ Hacking Workspace

Instructions for an agent (you) operating in this repo. Read the human-facing
`README.md` first for the high-level concept; this file is the **operational**
spec — what you actually do, how you talk to UOJ, and the rules that keep you
from breaking things.

## Goal

Produce **valid UOJ hacks**: for a problem whose hack is enabled, craft a single
input file that (a) passes the problem's validator, (b) is rejected by at least
one *covertly wrong* accepted solution, and (c) is therefore added to the problem's
Extra Tests. You usually do this by (1) finding a weak/buggy accepted submission,
(2) understanding *why* it's wrong, (3) constructing an input that triggers that
specific bug, and (4) verifying locally before submitting.

You may also be asked to **retrieve data from UO** (problem statements, submissions,
source code, hack feed). The section "Talking to UOJ" is the authoritative guide
for that.

---

## Repo layout (what's real vs. what's a placeholder)

```
uj-hack/
├── AGENTS.md            # this file
├── README.md            # human-facing overview
├── cred.json            # UOJ username/password — chmod 600, NEVER commit
├── problems/
│   └── 763_树哈希/       # one dir per problem. The 763 dir is a WORKING example.
│       ├── statement.md # problem statement (copy from UOJ)
│       ├── note.md      # hack guide: why this problem, the bug, construction
│       ├── correct.cpp  # reference correct solution
│       ├── weak.cpp     # the buggy solution you're exploiting
│       ├── hack.in      # the input that breaks weak.cpp
│       └── correct.bin / weak.bin   # compiled artifacts (regenerate, don't hand-edit)
├── tools/
│   ├── new_problem.sh   # scaffold a new problems/<id>_<name>/
│   ├── verify.sh        # compile correct+weak, run on hack.in, report diff
│   ├── hack.sh          # brute-force random inputs to find a diff (tree-specific)
│   └── uoj_api.py       # login / submit-hack via UOJ (see gotchas)
└── templates/
    ├── statement.md     # blank statement skeleton
    └── hack_763.md      # reusable hack-guide skeleton (copy into a new note.md)
```

The `763_树哈希` directory is a **reference example**, not a template. When you
start a new problem, scaffold it with `tools/new_problem.sh` — do not copy 763's
files in.

---

## The workflow (hacking one problem)

Follow this order. Skipping a step is how you end up with a rejected or invalid hack.

### 1. Pick a target
- Check the live hack feed: `https://uoj.ac/hacks?status=1`.
- Prefer problems with **many recent successful hacks** (weak solutions are easy to
  break and the bug class is known) over problems with zero hacks.
- Confirm the problem actually has hack enabled (the statement usually says so,
  e.g. "由于 Hack 机制的存在…").

### 2. Scaffold + capture the statement
```bash
tools/new_problem.sh <problem_id> <problem_name>
```
Then fetch the real statement from UOJ (see "Talking to UOJ") and save it to
`problems/<id>_<name>/statement.md`. Keep constraints verbatim — you'll need them
to keep your input valid.

### 3. Find a weak accepted submission
You need an *accepted* solution that is secretly wrong. Sources, in order of
preference:
1. The problem's **submission list** — filter to AC, scan for suspicious code
   (fixed hash modulus, missing edge-case handling, wrong formula, overflow-prone
   arithmetic).
2. The problem's **hack feed** — a hack that *failed* to break a given submission
   tells you that submission's likely weakness.
3. A known bug class from the statement's hints (763's hint → fixed hash modulus).

Save the chosen source to `problems/<id>_<name>/weak.cpp`.

### 4. Understand the bug (write it down)
Open `problems/<id>_<name>/note.md` and record:
- What the **correct** algorithm is.
- Exactly what the weak solution does wrong (point to the line).
- The **input property** that exposes it (e.g. "two subtrees whose child-hash
  multisets collide mod 1e9+7").
- Why a *correct* solution is unaffected (this is what makes the hack valid rather
  than just "both programs crash").

If you can't fill this in cleanly, you don't understand the bug yet — don't proceed.

### 5. Write a correct reference
Put a correct solution in `problems/<id>_<name>/correct.cpp`. It's your oracle:
if `weak` and `correct` agree on your input, your input doesn't expose the bug.

### 6. Construct the input
Write `problems/<id>_<name>/hack.in` so it triggers the bug. Use the construction
technique for the bug class (see `templates/hack_763.md` and the 763 example).
For collision/modulus bugs you may need `tools/hack.sh` or a small search script.

### 7. Verify locally (mandatory)
```bash
tools/verify.sh <problem_id>_<problem_name>
```
You want `✅ HACK WORKS`. If it says "correct and weak outputs are the same",
your input does not expose the bug — go back to step 6.

### 8. Submit to UOJ
```bash
python3 tools/uoj.py login                  # once; creds from cred.json
python3 tools/uoj.py hack <submission_id> --input problems/<id>_<name>/hack.in --wait 600
```
`uoj.py hack` returns the new hack id and (with `--wait`) polls until the
verdict. Confirm the hack landed on the feed with `python3 tools/uoj.py myhacks`.
(Or submit manually in the browser: the hack form is on the *submission* page,
not the problem page.)

### 9. Record it
Update the "Current targets" table in `README.md` with the outcome, and commit
`statement.md` / `note.md` (never `cred.json`, never `.bin` artifacts).

---

## Talking to UOJ (data fetching)

UOJ has no officially documented REST API, but its **web endpoints are stable** and
the HTML is parseable. This is how you retrieve problem/submission data. Prefer
`curl`/`requests` over scraping a rendered page. Always send a normal
`User-Agent`; be polite (a short sleep between pages; don't hammer).

### Endpoints

| What | URL |
|------|-----|
| Problem list | `https://uoj.ac/problems` |
| Problem page (statement) | `https://uoj.ac/problem/{id}` |
| **Submission list (AC only, login required)** | `https://uoj.ac/submissions?problem_id={id}&min_score=100&max_score=100&language={lang}&page={page}` |
| Submission detail (source) | `https://uoj.ac/submission/{id}` |
| Hack feed | `https://uoj.ac/hacks` (`?status=1` success, `?status=2` fail, `?hacker=NAME`) |
| Hack detail | `https://uoj.ac/hack/{id}` |

- `{lang}` is the language filter; `c++` / `c` / `pascal` etc. 10 rows per page.
- Paginate until a page returns no new submissions; sleep ~0.5 s between pages.

### The verified wire protocol (reverse-engineered, tested live)

**Login** (see `web/app/controllers/login.php` in UniversalOJ/UOJ-System):

1. `GET /login` → the page's inline JS contains both the CSRF `_token` and the
   client salt: `_token : "..."` and `md5($('#input-password').val(), "<salt>")`
   (live salt: `uoj233_wahaha!!!!`).
2. `POST /login` (urlencoded) with `_token`, `login=''`, `username`, and
   `password = hex(HMAC-MD5(key=salt, msg=plaintext_password))`.
3. The response body is exactly `ok` (or `failed`/`banned`/`expired`); the
   session cookie is `UOJSESSID`. Persist cookies + token in `.uoj_session.json`.

**Submitting a hack** — the hack form lives on the *submission* page
(`$hackable = score==100 && problem.hackable`), so a hack always targets one
submission id:

1. `GET /submission/{sid}` (logged in) → extract `name="_token" value="..."`.
2. `POST /submission/{sid}` (urlencoded is fine despite the form's multipart
   enctype; PHP fills `$_POST` either way) with, for the **live** uoj.ac form:
   - `_token`, `submit-hack=hack` (the submit button name)
   - `hack_hack_input_upload_type=editor`
   - `hack_hack_input_language=plain:direct` (plain input; a language name
     here means "compile & run a generator" instead)
   - `hack_hack_input_editor=<input text>`
   - `format_input_file=on` (auto-trim trailing junk; harmless for clean input)

   The open-source UOJ-System variant uses `input_upload_type` /
   `input_editor` / `use_formatter` instead — `tools/uoj.py submit_hack()`
   auto-detects which form the page contains.
3. On success the server answers `302 → /hacks`; your hack is the newest feed
   row filtered by `?hacker=<you>`. Errors render a message page (HTTP 200).

**Verdicts**: the hack is judged asynchronously (`Waiting` → `Judging` →
`Success!`/`Failed.`). A successful hack adds the input to the problem's Extra
Tests and *rejudges all submissions of that problem* (this can clog the judge
queue for a while — be patient with follow-up hacks on the same problem).

### Use the client, don't reimplement it

`tools/uoj.py` implements all of the above and is tested against the live
site (login, feed, statement, submissions, source, hack submit, polling).
CLI:

```bash
python3 tools/uoj.py login|whoami|feed|problem|submissions|source|hack|myhacks|status
```

### Reference parsers (proven patterns)

The two open-source tools that do exactly this — `memset0/uoj-auto-hack-automaton`
and `hanlin-ren/uoj-hacker` — are the canonical reference. The parsing logic is:

```python
# submission list -> [(submission_id, score), ...]
import re
def parse_submissions(html):
    pairs = []
    for m in re.finditer(r'<a href="/submission/(\d+)">(\d+)</a>', html):
        pairs.append((m.group(1), m.group(2)))
    return pairs

# submission detail -> source code
def parse_source(html):
    block = re.search(r'<pre><code class="[^"]*">(.*?)</code></pre>', html, re.S)
    if not block:
        raise ValueError("no source block")
    return html.unescape(block.group(1))
```

If you're scraping a problem statement, fetch `https://uoj.ac/problem/{id}`,
find the statement body (markdown in the page), and save it to `statement.md`.

### A minimal fetcher you can drop in

```python
import requests, re, time, html as h
UA = {"User-Agent": "Mozilla/5.0"}

def get(url):
    return requests.get(url, headers=UA, timeout=10).text

def submissions(problem_id, lang="c++", pages=5):
    out = []
    for p in range(1, pages + 1):
        url = f"https://uoj.ac/submissions?problem_id={problem_id}&min_score=100&max_score=100&language={lang}&page={p}"
        try:
            out += parse_submissions(get(url))
        except Exception:
            break
        time.sleep(0.5)
    return out

def source(submission_id):
    return parse_source(get(f"https://uoj.ac/submission/{submission_id}"))
```

---

## Local tools (what they do and when)

| Tool | Command | Use when |
|------|---------|----------|
| `new_problem.sh` | `tools/new_problem.sh <id> <name>` | Starting a brand-new problem |
| `verify.sh` | `tools/verify.sh <id>_<name> [input] [weak_src]` | **After** constructing an input — the gate before submission (exit 0 = hack works) |
| `hack.sh` | `tools/hack.sh <id>_<name> [attempts]` | Brute-forcing random inputs for a diff (tree-specific; see gotcha) |
| `uoj.py` | `tools/uoj.py <cmd>` | All UOJ traffic: login, feed, statement, submissions, source, **hack submission**, verdict polling |
| `uoj_api.py` | (deprecated shim) | Backwards compatibility only |

`verify.sh` and `hack.sh` are **compiled against the current directory** and expect
`correct.cpp` / `weak.cpp` in `problems/<id>_<name>/`. They write `correct.bin` /
`weak.bin` next to them. Re-run them after editing the `.cpp`; don't trust stale
`.bin` files.

---

## Rules & gotchas (read before you act)

1. **Never commit `cred.json`.** It's `chmod 600` for a reason. If it's in a
   diff, stop and scrub it (`git rm --cached cred.json`, rewrite history if needed).
2. **Never reuse a sample input.** UOJ rejects it. Your input must be a *new*
   valid instance.
3. **Your input must satisfy the constraints.** Read `statement.md` before
   generating. A "valid" hack that violates a constraint (e.g. a non-tree edge
   list, n out of range, duplicate edge) is rejected and wastes a turn.
4. **The hack must break the weak solution for the *right* reason.** If `weak`
   and `correct` differ only because your input is malformed, or because both
   programs are actually correct and just differ in formatting, it's not a real hack.
   Verify the *reason* (step 4 of the workflow), not just the diff.
5. **Verify before you submit.** `tools/verify.sh` is cheap; a rejected submission is
   not. Never skip step 7.
6. **Be polite to UOJ.** Sleep between paged requests, cap the number of pages, and
   don't run multiple scrapers in parallel. If you get a 429/503, back off.
7. **`tools/uoj.py` is the tested client.** It has performed real logins and
   real hack submissions against live uoj.ac (hack #17334, 2026-11-28). The
   field names above are what the live site actually uses — the open-source
   UOJ-System repo lags behind uoj.ac. `tools/uoj_api.py` is a deprecated shim.
8. **`hack.sh` is tree-specific.** Its `generate_input` only produces rooted trees
   (each node `i` connects to a random parent `< i`). It will not work for arbitrary
   problems. For a new problem type, either write a matching generator or use
   `verify.sh` with hand-crafted inputs.
9. **`.bin` artifacts are generated.** If you change `correct.cpp`/`weak.cpp`,
   re-run `verify.sh` (or `g++` yourself) so the binaries match the source.
10. **One problem = one directory.** Don't mix two problems' files. Don't edit
    `763_树哈希/` to prototype a new problem — scaffold a fresh dir.

---

## Definition of done (a hack is "done" when)

- [ ] `statement.md` captured from UOJ (constraints verbatim).
- [ ] `note.md` explains the bug and why the correct solution is unaffected.
- [ ] `weak.cpp` (buggy) and `correct.cpp` (oracle) both present and compiling.
- [ ] `hack.in` is a valid instance (passes constraints, not a sample).
- [ ] `tools/verify.sh <dir>` prints `✅ HACK WORKS`.
- [ ] The hack is submitted to UOJ and visible on the feed (or a clear next step
      is recorded if submission is blocked).
- [ ] `README.md` "Current targets" updated; `cred.json` and `.bin` not committed.

---

## References

- UOJ hack feed: <https://uoj.ac/hacks?status=1>
- UOJ problem list: <https://uoj.ac/problems>
- UOJ documentation: <https://vfleaking.github.io/uoj/>
- UOJ system source: <https://github.com/UniversalOJ/UOJ-System>
- Hacking tool references: <https://github.com/memset0/uoj-auto-hack-automaton>
  <https://github.com/hanlin-ren/uoj-hacker>
- UOJ-Bench (hacking benchmark): <https://github.com/hehezhou/UOJ-Bench>
