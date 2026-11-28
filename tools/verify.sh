#!/usr/bin/env bash
# verify.sh <problem_dir> [input_file] [weak_source]
#
# Compiles problems/<dir>/correct.cpp and the weak source (default weak.cpp),
# runs both on the input (default hack.in) and reports whether the hack works.
#
# Exit codes: 0 = hack works (outputs differ), 1 = does not work, 2 = setup error.
#
# The outputs are compared token-wise (whitespace-insensitive), mirroring the
# UOJ checkers; a TLE/RE/crash in the weak program also counts as a hack.
set -euo pipefail

if [[ $# -lt 1 ]]; then
  echo "Usage: verify.sh <problem_dir> [input_file] [weak_source]" >&2
  exit 2
fi

root="$(cd "$(dirname "$0")/.." && pwd)"
dir="$root/problems/$1"
in="${2:-hack.in}"
weak_src="${3:-weak.cpp}"

if [[ "$in" != /* && "$in" != ./* ]]; then
  in="$dir/$in"
fi
if [[ "$weak_src" != /* && "$weak_src" != ./* ]]; then
  weak_src="$dir/$weak_src"
fi
if [[ ! -f "$in" ]]; then
  echo "input file not found: $in" >&2; exit 2
fi
if [[ ! -s "$dir/correct.cpp" ]]; then
  echo "correct.cpp missing/empty in $dir" >&2; exit 2
fi
if [[ ! -s "$weak_src" ]]; then
  echo "weak source missing/empty: $weak_src" >&2; exit 2
fi

weak_base="$(basename "$weak_src" .cpp)"
correct_bin="$dir/correct.bin"
weak_bin="$dir/${weak_base}.bin"

compile() {  # compile <src> <bin>; tries several -std levels
  local src="$1" bin="$2"
  for std in c++20 c++17 c++14; do
    if g++ -O2 -std=$std -o "$bin" "$src" 2> /tmp/verify_compile.log; then
      echo "  compiled $(basename "$src") -> $(basename "$bin") (-std=$std)"
      return 0
    fi
  done
  echo "  COMPILE FAILED for $src:" >&2
  head -20 /tmp/verify_compile.log >&2
  return 1
}

compile "$dir/correct.cpp" "$correct_bin"
compile "$weak_src" "$weak_bin"

echo "=== running on: $in ==="

run_prog() {  # run_prog <bin> <outfile>; returns 0 ok / 124 timeout / other
  local bin="$1" out="$2"
  set +e
  timeout 30 "$bin" < "$in" > "$out" 2>/dev/null
  rc=$?
  set -e
  echo "$rc" > "$out.rc"
  return 0
}

run_prog "$correct_bin" /tmp/verify_correct.out
run_prog "$weak_bin" /tmp/verify_weak.out

cread=$(cat /tmp/verify_correct.out.rc)
wrc=$(cat /tmp/verify_weak.out.rc)

if [[ "$cread" != "0" ]]; then
  echo "correct: FAILED (rc=$cread) — oracle broken, fix correct.cpp first"
  exit 2
fi
echo "correct: OK -> $(head -c 100 /tmp/verify_correct.out | tr '\n' ' ')"

if [[ "$wrc" == "124" ]]; then
  echo "weak:    TLE (timeout) — that is a valid hack on UOJ"
  echo ""
  echo "✅ HACK WORKS: weak solution times out, correct solution passes"
  exit 0
elif [[ "$wrc" != "0" ]]; then
  echo "weak:    RE/crash (rc=$wrc) — that is a valid hack on UOJ"
  echo ""
  echo "✅ HACK WORKS: weak solution crashes, correct solution passes"
  exit 0
fi
echo "weak:    OK -> $(head -c 100 /tmp/verify_weak.out | tr '\n' ' ')"

# token-wise comparison (whitespace-insensitive, like UOJ's ncmp/wcmp checkers)
if diff <(tr -s ' \t\r\n' ' ' < /tmp/verify_correct.out | xargs -n1 echo) \
        <(tr -s ' \t\r\n' ' ' < /tmp/verify_weak.out | xargs -n1 echo) > /tmp/verify_diff.txt 2>&1; then
  echo ""
  echo "❌ HACK DOES NOT WORK: correct and weak outputs are the same"
  exit 1
else
  echo ""
  echo "✅ HACK WORKS: correct and weak outputs differ"
  echo "--- first differences ---"
  head -8 /tmp/verify_diff.txt
  exit 0
fi
