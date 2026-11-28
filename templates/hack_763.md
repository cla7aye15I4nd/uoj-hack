# Hacking 763 — 树哈希 (Tree Hashing / Non-isomorphic Subtrees)

## Why this is the best target

- **Explicitly a hack-target.** The statement's hint says:
  > 由于 Hack 机制的存在，不建议使用固定的哈希模数。
  ("Because of the Hack mechanism, do NOT use a fixed hash modulus.")
- **Most actively hacked right now.** 4 of the last 10 successful hacks on uoj.ac
  are on this problem (2026-11-25).
- **The bug is a single, well-known class** (fixed hash modulus → collision),
  so the construction is a classic, repeatable technique.

## The problem in one line

Given a rooted tree (root 1), count the number of **non-isomorphic** rooted
subtrees (one subtree per node). n ≤ 1e6.

## How a correct solution works

1. Root the tree at 1, do a DFS, compute for each node a canonical "shape"
   signature of the subtree rooted there.
2. The signature of a node = a hash of the multiset of signatures of its
   children (sorted, so order doesn't matter).
3. Count distinct signatures → answer.

A correct implementation uses a **random** 64-bit hash (the hint points to
`mt19937_64(chrono::...)`) and/or a large prime modulus, so two different
shapes almost never collide.

## The bug to exploit

A weak solution uses a **fixed** hash modulus (and often a fixed base), e.g.

```cpp
const long long MOD = 1e9 + 7;   // fixed!
const long long B  = 91138231;   // fixed!
// h(child-subtree) combined by: h = h * B + child_h  (mod MOD)
```

With a fixed modulus, the hash map is a small ring. By the pigeonhole /
birthday argument, two *different* multisets of child-shapes can produce the
same combined hash. A solver that counts distinct hashes will then treat two
non-isomorphic subtrees as the same → **undercount** → wrong answer.

## How to construct the hack (the core technique)

You need a tree where two non-isomorphic subtrees have the **same** combined
hash under the weak solution's fixed modulus.

### Step 1 — Identify the weak solution's hash parameters
If you can see the submission (UOJ shows code for public submissions), read off
`MOD` and `B`. If not, assume the common defaults (`1e9+7`, or a fixed base like
`91138231`, `131`, `13131`). The hack usually works for any of these.

### Step 2 — Find a collision in the hash function
The combined hash of a node with child-shapes `{s1, s2, ..., sk}` is:

```
H = (((0 * B + s1) * B + s2) * B + ... ) * B + sk   (mod MOD)   [one ordering]
```

(Exact form depends on the solution; mirror whatever the weak solution does.)

Two *different* multisets of child-shapes `{a_i}` and `{b_j}` collide when their
combined hashes are equal mod MOD. You can find such a pair by:

- **Brute force over small shapes.** Start from the smallest non-isomorphic
  shapes (single node, two children, etc.), compute their hashes, and look for
  two multisets with equal combined hash. With n ≤ 1e6 you have plenty of
  nodes to spare, so the tree can be large.
- **Birthday search.** Generate many random small shapes, compute their hashes,
  and look for a collision among the *combined* hashes. For a 1e9-modulus ring
  this is feasible with a few thousand shapes.
- **Linear-algebra / CRT trick (advanced).** If the hash is a polynomial in the
  child-shapes, you can solve for a collision directly.

### Step 3 — Build the tree
- Node 1 = root.
- Attach two nodes `u` and `v` as children of the root.
- Make the subtree rooted at `u` have child-shapes `{a_1, ..., a_k}`.
- Make the subtree rooted at `v` have child-shapes `{b_1, ..., b_l}`.
- Choose `{a_i}` and `{b_j}` to be the colliding pair from Step 2.
- Ensure the two subtrees are **structurally different** (different number of
  nodes, or different shape) so they are genuinely non-isomorphic.

Now the weak solution hashes `u` and `v` to the same value → counts them as
one shape → undercounts. The correct solution counts them as two → different
answer → **hack works**.

### Step 4 — Verify
```bash
./tools/verify.sh 763_树哈希
```
This compiles `correct.cpp` and `weak.cpp`, runs both on `hack.in`, and tells
you if the outputs differ.

## A concrete starting point (fill in after you know MOD/B)

```cpp
// sketch: find two multisets of child-shapes with equal combined hash
// shapes are represented by their hash; we only need the hash, not the tree
// Build a set of candidate shapes (single node, node with 1 child, etc.)
// For each pair of multisets (A, B) of candidate shapes, compute H(A), H(B)
// If H(A) == H(B) mod MOD and A != B (as multisets), we have a collision.
```

## Why the correct solution won't be affected

The correct solution uses a random 64-bit hash (or a large prime). The probability
that two *different* shapes collide under a random 64-bit hash is ~ n² / 2^65,
which is negligible for n ≤ 1e6. So the correct solution's answer is stable,
and only the weak (fixed-modulus) solution is broken.

## Checklist before submitting

- [ ] `hack.in` is a valid tree (n-1 edges, connected, no cycles, root 1).
- [ ] Two non-isomorphic subtrees collide under the weak solution's hash.
- [ ] `verify.sh` reports "HACK WORKS".
- [ ] The correct solution's answer ≠ the weak solution's answer.
- [ ] The hack is not the sample input.
- [ ] n is within the constraint (≤ 1e6).
