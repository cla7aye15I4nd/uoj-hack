#!/usr/bin/env python3
"""uoj_api.py — deprecated shim.

The real client lives in tools/uoj.py (login with CSRF token + HMAC-MD5
password hashing, hack submission against the *live* uoj.ac form field names,
feed/submission/statement scraping, verdict polling). This shim only keeps
the historical command names working:

  python3 tools/uoj_api.py login --username U --password P   -> uoj.py login
  python3 tools/uoj_api.py hack --problem-id N ...           -> see note

Note: the old `hack --problem-id` interface never worked — hacks target a
*submission*, not a problem. Use:
  python3 tools/uoj.py hack <submission_id> --input <file> --wait 600
"""
import subprocess
import sys
from pathlib import Path

UOJ = Path(__file__).resolve().parent / "uoj.py"


def main():
    args = sys.argv[1:]
    if not args:
        print(__doc__)
        sys.exit(2)
    if args[0] == "login":
        # creds come from cred.json in uoj.py; --username/--password accepted
        # for backwards compatibility but must match cred.json semantics
        subprocess.run([sys.executable, str(UOJ), "login"], check=False)
    elif args[0] == "hack":
        print("hacks target a submission, not a problem. Use:\n"
              f"  python3 tools/uoj.py hack <submission_id> --input <file> --wait 600",
              file=sys.stderr)
        sys.exit(2)
    elif args[0] == "submissions":
        rest = [a for a in args[1:] if not a.startswith("--")]
        pid = rest[0] if rest else None
        cmd = [sys.executable, str(UOJ), "submissions"]
        if pid:
            cmd += [pid, "--pages", "5"]
        subprocess.run(cmd, check=False)
    else:
        subprocess.run([sys.executable, str(UOJ)] + args, check=False)


if __name__ == "__main__":
    main()
