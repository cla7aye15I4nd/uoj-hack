# UOJ Local & Live Hack Report

- Updated: `2026-12-02T01:45:47.453027877+00:00`
- Emulated Environments: **11**
- Local Verified Candidates: **15** (`9` queued, `1` skipped)
- Live UOJ Submissions: **5** (`3` Success!, `0` Failed., `2` Pending)

## Live Submitted Hacks

| Hack ID | Problem | Submission | Language | Trigger | Verdict | Payload | Summary |
|---:|---:|---:|---|---|---|---|---|
| [#17348](https://uoj.ac/hack/17348) | [#79](https://uoj.ac/problem/79) | [#876796](https://uoj.ac/submission/876796) | `plain:direct` | `TLE_DIVERGENCE` | **Waiting** | `envs/79_general_matching/tests/hack_876796_tle.in` | blossom() updates flat root[u]=root[v]=r without DSU find(), leaving stale root[] on inner blossoms; 31 edge-ordered 16-vertex copies reliably bypass random greedy and trigger an infinite fa[] cycle in augment() (1281/2000 per copy, 30/30 TLE locally). |
| [#17347](https://uoj.ac/hack/17347) | [#219](https://uoj.ac/problem/219) | [#896689](https://uoj.ac/submission/896689) | `plain:direct` | `OUTPUT_DIFF` | **Waiting** | `envs/219_excellent_splitting/tests/hack_896689_wa.in` | Single-modulus polynomial hash (mod 10^9+7, base 37) collides on cehegcefeghe vs cdheechcgghh -> outputs 3 instead of 2 |
| [#17346](https://uoj.ac/hack/17346) | [#111](https://uoj.ac/problem/111) | [#880457](https://uoj.ac/submission/880457) | `C++17` | `TLE_DIVERGENCE` | **Success!** | `envs/111_jakarta_skyscrapers/tests/gen_hack_880457_tle.cpp` | 0-1 BFS missing visited check on push/pop allows dual-chain injection of ~250M duplicate deque pushes -> TLE |
| [#17345](https://uoj.ac/hack/17345) | [#127](https://uoj.ac/problem/127) | [#876013](https://uoj.ac/submission/876013) | `C++17` | `TLE_DIVERGENCE` | **Success!** | `envs/127_program_analysis/tests/gen_hack_876013_tle.cpp` | unordered_map<int,int> identity hash collision against reserve(2*n) prime bucket 202409 -> TLE |
| [#17344](https://uoj.ac/hack/17344) | [#151](https://uoj.ac/problem/151) | [#807684](https://uoj.ac/submission/807684) | `plain:direct` | `OUTPUT_DIFF` | **Success!** | `envs/151_doudizhu/tests/hack_807684_wa.in` | DFS search node limit ++Time >= 800000 truncates prematurely (outputs 5 instead of 4) |

## Queued Local Verified Candidates

| Problem | Submission | Language | Trigger | Payload | Summary |
|---:|---:|---|---|---|---|
| [#219](https://uoj.ac/problem/219) | [#864390](https://uoj.ac/submission/864390) | `plain:direct` | `RE_DIVERGENCE` | `envs/219_excellent_splitting/tests/hack_864390_re.in` | When n=1 and s="b", SA doubling loop w<n is skipped so rk[1]=2, j=sa[1]=1=i, causing infinite out-of-bounds loop in Kasai -> SIGSEGV |
| [#219](https://uoj.ac/problem/219) | [#864391](https://uoj.ac/submission/864391) | `plain:direct` | `RE_DIVERGENCE` | `envs/219_excellent_splitting/tests/hack_864391_re.in` | When n=1 and s="b", SA doubling loop w<n is skipped so rk[1]=2, j=sa[1]=1=i, causing infinite out-of-bounds loop in Kasai -> SIGSEGV |
| [#219](https://uoj.ac/problem/219) | [#864357](https://uoj.ac/submission/864357) | `plain:direct` | `RE_DIVERGENCE` | `envs/219_excellent_splitting/tests/hack_864357_re.in` | When n=1, SA::calc skips doubling leaving unnormalized rk[0]=s[0]; get_height writes h[rk[0]]=0 out-of-bounds, corrupting heap across T=3 -> SIGSEGV |
| [#219](https://uoj.ac/problem/219) | [#864358](https://uoj.ac/submission/864358) | `plain:direct` | `RE_DIVERGENCE` | `envs/219_excellent_splitting/tests/hack_864358_re.in` | When n=1, SA::calc skips doubling leaving unnormalized rk[0]=s[0]; get_height writes h[rk[0]]=0 out-of-bounds, corrupting heap across T=3 -> SIGSEGV |
| [#317](https://uoj.ac/problem/317) | [#879002](https://uoj.ac/submission/879002) | `plain:direct` | `SPJ_FAIL` | `envs/317_game/tests/hack_879002_spj.in` | Unseeded rand() deterministically uses seed 1 and only runs 1<<d=2 trials at d=1; first two rand()%3 calls both forbid 'b' so target car B is missed and -1 is output |
| [#317](https://uoj.ac/problem/317) | [#871595](https://uoj.ac/submission/871595) | `C++17` | `SPJ_FAIL` | `envs/317_game/tests/gen_hack_871595_spj.cpp` | Fixed seed mt19937(0xd000721) shuffles 3^8=6561 states in 3*N 2-SAT; forcing BCBABCCA at the 8 x-positions pushes earliest compatible mask to index 218, triggering the 1.9s wall-clock cutoff and printing -1 |
| [#79](https://uoj.ac/problem/79) | [#801421](https://uoj.ac/submission/801421) | `plain:direct` | `TLE_DIVERGENCE` | `envs/79_general_matching/tests/hack_801421_tle.in` | blossom() updates flat root[u]=root[v]=a without DSU find(), leaving stale root[] on inner blossoms; deterministic 16-vertex 18-edge nested blossom graph corrupts parent[] into a cycle and infinite-loops. |
| [#79](https://uoj.ac/problem/79) | [#801032](https://uoj.ac/submission/801032) | `plain:direct` | `TLE_DIVERGENCE` | `envs/79_general_matching/tests/hack_801032_tle.in` | blossom() updates flat rt[u]=rt[v]=a without DSU find(), leaving stale rt[] on inner blossoms; deterministic 16-vertex 18-edge nested blossom graph survives greedy warm-start and corrupts parent[] into a cycle causing an infinite loop. |
| [#79](https://uoj.ac/problem/79) | [#824255](https://uoj.ac/submission/824255) | `plain:direct` | `TLE_DIVERGENCE` | `envs/79_general_matching/tests/hack_824255_tle.in` | blo() updates flat fa[x]=fa[y]=fa[lca] without DSU find(), leaving stale fa[] on inner blossoms; deterministic 16-vertex 18-edge nested blossom graph corrupts pre[] into a cycle causing an infinite loop. |

## Skipped Candidates

| Problem | Submission | Reason | Payload |
|---:|---:|---|---|
| #151 | #832618 | `not_hackable` | `envs/151_doudizhu/tests/hack_832618_wa.in` |

## Emulated Problem Environments

| Env | Local Candidates |
|---|---:|
| `111_jakarta_skyscrapers` | 1 |
| `11_ydc_tree` | 0 |
| `127_program_analysis` | 1 |
| `151_doudizhu` | 2 |
| `179_linear_programming` | 0 |
| `219_excellent_splitting` | 5 |
| `220_grid` | 0 |
| `317_game` | 2 |
| `624_card_game` | 0 |
| `71_k_small_cuts` | 0 |
| `79_general_matching` | 4 |
