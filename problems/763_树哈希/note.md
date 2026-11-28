# Hacking 763 — 树哈希 (non-isomorphic rooted subtrees)

## The problem

Given a rooted tree (root 1), count the number of **non-isomorphic** rooted
subtrees (one subtree per node). Two rooted trees are isomorphic iff they have
the same size and there is a bijection preserving the ancestor relation.
n ≤ 10^6, 5 s, 512 MB.

The statement explicitly warns:

> 提示：由于 Hack 机制的存在，不建议使用固定的哈希模数。
> ("Because of the Hack mechanism exists, a fixed hash modulus is not recommended.")

Anything deterministic in the hash is a target.

## Attack overview (what this directory implements)

Scrape AC submissions → classify their hash scheme → for **deterministic
sum-hash schemes**, construct a collision with a Wagner 8-tree subset-sum
search → verify locally against an exact oracle → submit.

### The weak scheme (the dominant one on the AC list)

```
h[leaf] = C                                  (C = 1 or 114514)
h[u]    = C + Σ_children F(h[v])   (mod 2^64)
```

where `F` is a fixed xorshift mixer (e.g. `x^=x<<13; x^=x>>7; x^=x<<17`).
No modulus, no randomness: the hash is a *sum* of a fixed function of each
child hash. Real submissions using exactly this scheme (all AC when found):

| submission | author | C | F (shifts) | status after hack |
|-----------:|--------|---:|------------|-------------------|
| #895872 | Z_301 | 114514 | `<<13, >>7, <<17` | **hacked** (100 → 97) |
| #895907 | cjr2010 | 114514 | `<<11, >>4, <<5, >>14` | hacked |
| #872670 | HuangHanSheng | 1 | `<<11, >>4, <<5, >>13` | hacked |
| #872074 | — | 1 | `+10961145, <<13, ~>>7, <<17` (signed) | input generated & verified |

(`~>>` marks an *arithmetic* right shift — submission #872074 hashes with
signed `long long`, so its `>>` sign-extends; the generator's `~N` step
syntax reproduces that exactly.)

### Why the scheme is wrong

The answer is the number of *distinct hash values* over all nodes. Equal
shapes always get equal hashes (the hash is a deterministic function of the
tree), so `#distinct-hashes ≤ #shapes`. If two **non-isomorphic** subtrees
get the **same** hash, the program undercounts — a wrong answer on any tree
containing that pair.

### The construction (gen_wagner.cpp)

1. **Pool of achievable hashes.** Small subtrees whose hashes we can compute:
   - `star(k)` = node with k leaves → hash `C + k·F(C)`
   - `T(K)` = node with children `star(k1)…star(km)` → hash `C + Σ F(star(ki))`
2. **Collision search.** Find 8 pool values `v1..v4, w1..w4` with
   `F(v1)+F(v2)+F(v3)+F(v4) ≡ F(w1)+F(w2)+F(w3)+F(w4) (mod 2^64)`
   via Wagner's 8-tree algorithm: 8 lists of 2^20 achievable values, match
   (sum ≡ 0 mod 2^21) at level 1, (mod 2^42) at level 2, full 64 bits at
   level 3. The right-hand lists store *negated* values so the zero-sum
   encodes equality. ~4000 solutions appear in ~5 s; we take the first one
   whose 8 K-multisets are pairwise distinct.
3. **Emit the tree.** Root `R` with children `P1` (children `T(v1..v4)`) and
   `P2` (children `T(w1..w4)`).
   Then `h(P1) = h(P2)` **exactly** (both are `C + ΣF(...)` with equal sums),
   but `P1 ≇ P2` (their children multisets are pairwise non-isomorphic).
   So the weak program undercounts by exactly 1:
   weak = 34 / true = 35 on the emitted tree.
4. **Self-verification.** The generator re-simulates the target hash on the
   emitted tree and asserts `h(P1) == h(P2)`; it also computes the exact
   (canonical-form) answer and asserts `weak < true`.

Size: ~6 000 nodes (n ≤ 10^6, well inside constraints; not a sample input;
connected and acyclic by construction — verified).

Usage:

```bash
g++ -O2 -o gen gen_wagner.cpp
./gen 114514 13 -7 17    hack.in        hack.in   1   # target #895872
./gen 114514 11 -4 5 -14 hack_895907.in 2           # target #895907
./gen 1 11 -4 5 -13      hack_872670.in 3           # target #872670
./gen 1 +10961145 13 ~7 17 hack_872074.in 4         # target #872074 (signed mixer)
```

## The oracle

`correct.cpp` is exact: it assigns each subtree a canonical id = the id of its
sorted list of child canonical ids (map<vector<int>,int>). The number of
distinct ids *is* the number of isomorphism classes. No hashing, no
randomness, no chance of a wrong oracle.

## Verification

```bash
tools/verify.sh 763_树哈希 hack.in weak.cpp             # 35 vs 34  ✅
tools/verify.sh 763_树哈希 hack_895907.in weak_895907.cpp  # 37 vs 36  ✅
tools/verify.sh 763_树哈希 hack_872670.in weak_872670.cpp  # 40 vs 39  ✅
tools/verify.sh 763_树哈希 hack_872074.in weak_872074.cpp  # 41 vs 40  ✅
```

All three weak programs output the correct answer (4) on the official sample,
i.e. they are genuinely-AC solutions with a covert error, not broken programs.

## Submission record

| hack id | submission | result | note |
|--------:|-----------:|--------|------|
| #17334 | #895872 | **Success!** | 2026-11-28, input added to Extra Tests, submission score 100 → 97 |
| #17335 | #895907 | submitted (queued) | verified locally 37 vs 36 |
| — | #872670 | input ready | verified locally 40 vs 39; submission mid-rejudge, form hidden |
| — | #872074 | input ready | verified locally 41 vs 40; same |

**Queue dynamics (learned the hard way):** a successful hack triggers a mass
rejudge of every submission of the problem, and the judge's priority is
new submissions > custom tests > rejudges > hacks. After hack #17334, ~3000
rejudges are queued ahead of hack #17335 (the sweep moves oldest→newest by
submission id). Expect hours-to-days of delay for follow-up hacks on the
same problem. The judge fetch code confirming this:
`web/app/controllers/judge/submit.php` → `findSubmissionToJudge()`.

## Firing the remaining hacks (when the rejudge clears)

```bash
# check whether the targets are AC + hackable again:
python3 tools/uoj.py source 872670 | head -1   # hackable=True in the summary
# then:
python3 tools/uoj.py hack 872670 --input problems/763_树哈希/hack_872670.in --wait 600
python3 tools/uoj.py hack 872074 --input problems/763_树哈希/hack_872074.in --wait 600
```
(If a target dropped below 100 during the rejudge, pick a fresh target with
`python3 tools/hunt_weak.py 763 --pages 8` instead and regenerate an input
with `gen_wagner.cpp` for its exact C/mixer.)

## Finding targets automatically

`tools/hunt_weak.py 763 --pages N` downloads AC sources and classifies them
against the signature library (deterministic-sum-hash / time-seeded rng /
randomized / canonical-form), printing the Wagner-attackable submission ids.
This is how the four targets above were found (the manual version of the
same grep is what seeded the signature library).

## Other schemes on the AC list (for future reference)

- **Random mask xorshift** (`mask = mt19937_64(seed)()`, xorshift with mask):
  the OI-wiki "safe" scheme. Breakable only if the seed is predictable
  (`time(0)`-seeded — several successful hacks on the feed did exactly this);
  otherwise not worth attacking.
- **Randomized multiplicative hash mod ~10^18** (`f = X·∏(f_child+Y) mod P`):
  appears safe.
- **Canonical-form labelling** (map sorted child ids): exact, unhackable —
  this is the correct approach.
- The archived `weak_fixedmod.cpp` + `hack_fixedmod.in` keep the original
  fixed-modulus-1e9+7 example from the repo's first iteration.

## Notes on time-seeded submissions (observed from the hack feed)

Submissions #579567/#580144/#646664/#895831 were hacked by others via
**seed prediction**: they seed with `time(0)` / `steady_clock`, so the hacker
guesses the judge-time second, crafts an input colliding for that specific
seed, and simply retries if the guess is off (the feed shows exactly one
failed + one successful retry one second apart). Robust but needs luck;
deterministic targets are strictly better.
