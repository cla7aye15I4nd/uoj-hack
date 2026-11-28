#!/usr/bin/env bash
# new_problem.sh <problem_id> <problem_name>
# Creates problems/<id>_<name>/ with a skeleton for hacking that problem.
set -euo pipefail

if [[ $# -ne 2 ]]; then
  echo "Usage: new_problem.sh <problem_id> <problem_name>" >&2
  exit 1
fi

id=$1
name=$2
root="$(cd "$(dirname "$0")/.." && pwd)"
dir="$root/problems/${id}_${name}"
mkdir -p "$dir"

# Copy the problem statement template if it exists
if [[ -f "$root/templates/statement.md" ]]; then
  cp "$root/templates/statement.md" "$dir/statement.md"
fi

# Create empty placeholders the user will fill in
touch "$dir/correct.cpp"   # YOUR correct solution (for verification)
touch "$dir/weak.cpp"      # A known-buggy solution (to understand the hack)
touch "$dir/hack.in"        # The hack: input that breaks the weak solution
touch "$dir/note.md"        # Your notes: bug, construction, why it breaks

echo "Created $dir"
echo "Fill in: correct.cpp, weak.cpp, hack.in, note.md, statement.md"
