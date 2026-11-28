#!/usr/bin/env bash
# hack.sh - Generate a hack for a problem by brute-forcing random inputs.
#
# Usage:
#   ./hack.sh <problem_dir> [num_attempts]
#
# This will:
# 1. Generate random inputs for the problem.
# 2. Run the correct and weak solutions on each input.
# 3. If they differ, save the input as the hack and exit.
set -euo pipefail

if [[ $# -lt 1 ]]; then
  echo "Usage: $0 <problem_dir> [num_attempts]" >&2
  exit 1
fi

problem_dir="$1"
num_attempts="${2:-100}"

root="$(cd "$(dirname "$0")/.." && pwd)"
dir="$root/problems/$problem_dir"

# Generate a random tree input
generate_input() {
  local n=$1
  echo "$n"
  for i in $(seq 2 $n); do
    # Random parent from 1 to i-1
    local parent=$((RANDOM % (i - 1) + 1))
    echo "$i $parent"
  done
}

echo "Generating $num_attempts random inputs..."
for attempt in $(seq 1 "$num_attempts"); do
  # Random tree size between 100 and 1000
  n=$((RANDOM % 900 + 100))
  input_file="$dir/hack_input_$attempt.txt"

  generate_input "$n" > "$input_file"

  # Run correct and weak solutions
  correct_out="$dir/correct_output_$attempt.txt"
  weak_out="$dir/weak_output_$attempt.txt"
  
  if [[ -f "$dir/correct.bin" ]]; then
    timeout 30 "$dir/correct.bin" < "$input_file" > "$correct_out" 2>/dev/null
  fi
  if [[ -f "$dir/weak.bin" ]]; then
    timeout 30 "$dir/weak.bin" < "$input_file" > "$weak_out" 2>/dev/null
  fi
  
  # Compare outputs
  if [[ -f "$correct_out" && -f "$weak_out" ]]; then
    if ! diff -q "$correct_out" "$weak_out" > /dev/null 2>&1; then
      echo "Found hack on attempt $attempt!"
      cp "$input_file" "$dir/hack.in"
      echo "Hack saved to $dir/hack.in"
      exit 0
    fi
  fi
  
  # Clean up
  rm -f "$correct_out" "$weak_out"
  
  if [[ $((attempt % 10)) -eq 0 ]]; then
    echo "Attempt $attempt / $num_attempts..."
  fi
done

echo "No hack found after $num_attempts attempts."
exit 1
