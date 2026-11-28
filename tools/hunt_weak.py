#!/usr/bin/env python3
"""hunt_weak.py — find weak AC submissions for a UOJ problem automatically.

Downloads the newest AC submissions of a problem (via tools/uoj.py), saves the
sources, and classifies each one against a library of known bug signatures.
Currently ships signatures for UOJ 763-style tree hashing:

  * deterministic sum-hash  h[u] = C + Σ F(h[child])  (mod 2^64)  → hackable
    with gen_wagner.cpp (Wagner 8-tree collision)
  * time-seeded rng (mt19937(time(0)) / steady_clock)  → breakable via seed
    prediction only (retry hacks until the second matches)
  * randomized masks / random-mod multiplicative hashes  → usually safe
  * canonical-form labelling  → exact, not hackable

Usage:
  python3 tools/hunt_weak.py 763 --pages 3 --out /tmp/763src
  python3 tools/hunt_weak.py 763 --pages 3 --fresh   # only new downloads
"""
from __future__ import annotations

import argparse
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from uoj import UOJClient  # noqa: E402

POLITE_DELAY = 0.55


def classify(src: str) -> list[str]:
    """Return the list of bug signatures matched by this source."""
    tags = []

    # --- deterministic xorshift/sum tree hash (UOJ 763 family) ---
    # look for the h[u] = C + sum(F(h[child])) shape
    has_sum_accum = re.search(r'(h|a|res|val|f)\w*\s*\+=\s*\w+\(\s*\w+\[\w+\]\s*\)', src)
    has_sum_accum = has_sum_accum or re.search(r'res\s*\+=\s*\w+\(\s*u\s*,\s*v\s*\)', src)
    mixer = re.search(r'\w+\s+(\w+)\s*\(\s*(ull|u64|i64|ll|unsigned long long|long long)\s+\w+\s*\)\s*\{([^}]*(<<|>>)[^}]*)\}',
                      src)
    if has_sum_accum and mixer:
        body = mixer.group(3)
        steps = re.findall(r'(\w+)\s*\^?=\s*(\w+)\s*(<<|>>)\s*(\d+)', body)
        add = re.search(r'(\w+)\s*\+=\s*(\d+)', body)
        if steps or add:
            sig = "deterministic-sum-hash: F ="
            for lhs, rhs, op, k in steps:
                signed = bool(re.search(r'\b(i64|ll|long long)\b', mixer.group(2)))
                if op == ">>" and signed:
                    sig += f" ~{k}"          # arithmetic shift
                else:
                    sig += f" {op}{k}"
            if add:
                sig += f" +{add.group(2)}"
            # initial constant C: h[u] = <const> ...
            c = re.search(r'(h|a|res|val|f)\w*\[\w+\]\s*=\s*(\d+)', src) or \
                re.search(r'(?:i64|ll|ull|u64)\s+res\s*=\s*(\d+)', src)
            if c:
                sig += f"  (C from source: {c.group(2)})"
            tags.append(sig)

    # --- rng sources ---
    if re.search(r'mt19937(_64)?\s*\w*\(\s*(time\s*\(|nullptr|chrono)', src):
        tags.append("time-seeded-rng (seed predictable)")
    elif re.search(r'mt19937|mt19937_64|random_device', src):
        tags.append("randomized (probably safe)")

    # --- canonical form (exact) ---
    if re.search(r'map\s*<\s*vector\s*<\s*int\s*>\s*,', src):
        tags.append("canonical-form (exact, not hackable)")

    # --- fixed modulus ---
    if re.search(r'const\s+\w+\s+(mod|MOD|p|P)\s*=\s*(1000000007|998244353|1000000009|1e9\s*\+\s*7)', src):
        if 'randomized' not in ' '.join(tags):
            tags.append("fixed-modulus hash")
    return tags


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pid", type=int)
    ap.add_argument("--pages", type=int, default=3)
    ap.add_argument("--out", default=None, help="dir for sources (default /tmp/p<pid>src)")
    ap.add_argument("--fresh", action="store_true", help="classify only newly downloaded")
    args = ap.parse_args()

    out = Path(args.out or f"/tmp/p{args.pid}src")
    out.mkdir(parents=True, exist_ok=True)
    c = UOJClient()

    subs = c.submissions(args.pid, pages=args.pages)
    print(f"{len(subs)} AC submissions listed; downloading sources to {out}")
    results = []
    for i, row in enumerate(subs):
        sid = row["id"]
        f = out / f"{sid}.cpp"
        if f.exists():
            if args.fresh:
                continue
        else:
            try:
                info = c.submission_source(sid)
                f.write_text(info["source"])
                time.sleep(POLITE_DELAY)
            except Exception as e:
                print(f"  #{sid}: ERR {str(e)[:60]}")
                continue
        src = f.read_text()
        tags = classify(src)
        results.append((sid, tags))

    print("\n=== classification ===")
    for sid, tags in results:
        marker = "🎯 " if any(t.startswith("deterministic-sum-hash") for t in tags) else "   "
        print(f"{marker}#{sid}: {'; '.join(tags) if tags else 'no signature matched'}")

    targets = [sid for sid, tags in results
               if any(t.startswith("deterministic-sum-hash") for t in tags)]
    print(f"\n{len(targets)} Wagner-attackable target(s): {targets}")


if __name__ == "__main__":
    main()
