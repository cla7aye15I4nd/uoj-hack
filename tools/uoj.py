#!/usr/bin/env python3
"""uoj.py — a UOJ web client for the hacking workflow.

Reverse-engineered from the live site + UniversalOJ/UOJ-System source:

  * login    : POST /login with _token + HMAC-MD5(password, client_salt),
               where both the token and the salt are embedded in the login
               page's JavaScript.  Response body is exactly 'ok' on success.
  * hack     : the hack form lives on the *submission* page
               (POST /submission/{id}); field names differ between the live
               site (hack_hack_input_* + format_input_file, auto-detected)
               and the open-source system (input_*, use_formatter);
               302-redirects to /hacks on success.
  * verdicts : hacks are judged asynchronously; a successful hack adds the
               input to the problem's Extra Tests and rejudges all its
               submissions (queue priority: new submissions > rejudges >
               hacks — expect hours of delay on heavily-rejudged problems).
  * scraping : hack feed (/hacks), submissions list (/submissions, login
               required), submission source (/submission/{id}, login
               required), problem statement (/problem/{id}).

Session cookies are persisted to .uoj_session.json (gitignored).

Commands (run `python3 tools/uoj.py <cmd> --help` for details):

  login                       log in (creds from cred.json by default)
  whoami                      print the logged-in user
  feed [filters]              dump the hack feed (JSON lines)
  problem <pid> [--save DIR]  fetch a problem statement
  submissions <pid> [opts]    list AC submissions of a problem
  source <sid> [--out FILE]   fetch a submission's source code
  hack <sid> --input FILE     submit a hack against a submission
  myhacks                     list hacks submitted by me
  status <hack_id>            show one hack's result (poll with --wait)
"""
from __future__ import annotations

import argparse
import hashlib
import hmac
import html as html_mod
import json
import re
import sys
import time
from pathlib import Path

import requests

BASE = "https://uoj.ac"
UA = {"User-Agent": "Mozilla/5.0 (X11; Linux x86_64) uoj-hack-workspace/1.0"}
ROOT = Path(__file__).resolve().parent.parent
SESSION_FILE = ROOT / ".uoj_session.json"
CRED_FILE = ROOT / "cred.json"

POLITE_DELAY = 0.6  # seconds between paged requests


class UOJError(Exception):
    pass


def _strip_tags(s: str) -> str:
    return re.sub(r"\s+", " ", re.sub(r"<[^>]+>", " ", s)).strip()


class UOJClient:
    def __init__(self, session_file: Path = SESSION_FILE):
        self.s = requests.Session()
        self.s.headers.update(UA)
        self.session_file = session_file
        if session_file.exists():
            try:
                data = json.loads(session_file.read_text())
                for k, v in data.get("cookies", {}).items():
                    self.s.cookies.set(k, v, domain=".uoj.ac")
                self.username = data.get("username")
            except (json.JSONDecodeError, KeyError):
                pass
        self.username = getattr(self, "username", None)

    # ---- low level ----------------------------------------------------

    def _request(self, method: str, path: str, **kw):
        url = path if path.startswith("http") else BASE + path
        for attempt in range(3):
            try:
                r = self.s.request(method, url, timeout=20, **kw)
                if r.status_code in (429, 502, 503):
                    time.sleep(3 * (attempt + 1))
                    continue
                return r
            except requests.RequestException:
                if attempt == 2:
                    raise
                time.sleep(2 * (attempt + 1))
        raise UOJError(f"repeated failures fetching {url}")

    def _get(self, path: str, **kw):
        return self._request("GET", path, **kw)

    def _post(self, path: str, **kw):
        return self._request("POST", path, **kw)

    def _save_session(self):
        self.session_file.write_text(json.dumps({
            "cookies": {c.name: c.value for c in self.s.cookies},
            "username": self.username,
        }))
        try:
            self.session_file.chmod(0o600)
        except OSError:
            pass

    def _page_token(self, path: str) -> str:
        """Fetch a page and extract the CSRF token of its first form."""
        r = self._get(path)
        m = re.search(r'name="_token" value="([0-9A-Za-z]{60})"', r.text)
        if not m:  # login page puts the token in inline JS instead
            m = re.search(r'_token\s*:\s*"([0-9A-Za-z]{60})"', r.text)
        if not m:
            raise UOJError(f"no CSRF token found on {path}")
        return m.group(1)

    # ---- auth ----------------------------------------------------------

    def login(self, username: str, password: str) -> None:
        r = self._get("/login")
        token = re.search(r'_token\s*:\s*"([0-9A-Za-z]{60})"', r.text)
        salt = re.search(
            r"md5\(\$\('#input-password'\)\.val\(\),\s*\"([^\"]+)\"\)", r.text)
        if not token or not salt:
            raise UOJError("could not parse _token/client salt from /login")
        # server: user.password == md5(username . HMAC-MD5(salt, password))
        pw = hmac.new(salt.group(1).encode(), password.encode(),
                      hashlib.md5).hexdigest()
        r = self._post("/login", data={
            "_token": token.group(1),
            "login": "",
            "username": username,
            "password": pw,
        })
        if r.text.strip() != "ok":
            raise UOJError(f"login failed: {r.text.strip()!r}")
        self.username = username
        self._save_session()
        print(f"logged in as {username}")

    def logged_in(self) -> bool:
        r = self._get("/login", allow_redirects=False)
        return r.status_code == 302

    def require_login(self) -> None:
        if not self.logged_in():
            raise UOJError("not logged in — run `python3 tools/uoj.py login`")

    # ---- scraping ------------------------------------------------------

    @staticmethod
    def _parse_feed_rows(html: str) -> list[dict]:
        rows = []
        for tr in re.findall(r"<tr[^>]*>([\s\S]*?)</tr>", html):
            links = re.findall(r'href="(/hack/\d+|/submission/\d+|https?://uoj\.ac/problem/\d+)"', tr)
            if "/hack/" not in " ".join(links):
                continue
            cells = [_strip_tags(c) for c in re.findall(r"<td[^>]*>([\s\S]*?)</td>", tr)]
            hid = re.search(r"/hack/(\d+)", " ".join(links))
            sid = re.search(r"/submission/(\d+)", " ".join(links))
            pid = re.search(r"/problem/(\d+)", " ".join(links))
            if not hid or not sid:
                continue
            rows.append({
                "hack_id": int(hid.group(1)),
                "submission_id": int(sid.group(1)),
                "problem_id": int(pid.group(1)) if pid else None,
                "cells": cells,  # [id, submission, problem, hacker, owner, result, time]
            })
        return rows

    def feed(self, status: int | None = None, hacker: str | None = None,
             owner: str | None = None, pages: int = 1) -> list[dict]:
        """Fetch hack feed rows. status: None=all, 1=success, 2=fail."""
        out = []
        for page in range(1, pages + 1):
            params = {"page": page}
            if status:
                params["status"] = status
            if hacker:
                params["hacker"] = hacker
            if owner:
                params["owner"] = owner
            r = self._get("/hacks", params=params)
            rows = self._parse_feed_rows(r.text)
            if not rows:
                break
            out.extend(rows)
            if page < pages:
                time.sleep(POLITE_DELAY)
        return out

    def problem(self, pid: int) -> dict:
        """Fetch problem title + statement text (markdown-ish)."""
        r = self._get(f"/problem/{pid}")
        title_m = re.search(r"<title>([^<]*)</title>", r.text)
        title_txt = _strip_tags(title_m.group(1)) if title_m else ""
        if r.status_code == 404 or "404" in title_txt.split(" ")[:2]:
            raise UOJError(f"problem {pid} not found")
        m = re.search(r'<h1 class="page-header[^"]*">\s*#(\d+)\.\s*([^<]+?)\s*</h1>', r.text)
        title = m.group(2).strip() if m else f"problem {pid}"
        art = re.search(r'<div class="tab-pane active" id="tab-statement">([\s\S]*?)</div>\s*<div class="tab-pane', r.text)
        if not art:
            art = re.search(r'id="tab-statement">([\s\S]*?)<div class="tab-pane', r.text)
        stmt_html = art.group(1) if art else ""
        # block-level tags -> newlines so the text dump stays readable
        text = re.sub(r"</(p|div|h1|h2|h3|h4|li|pre|blockquote|tr)>", "\n", stmt_html)
        text = re.sub(r"<(br|hr)\s*/?>", "\n", text)
        text = _strip_tags_keep_ws(text)
        return {"id": pid, "title": title, "statement": text.strip()}

    def submissions(self, pid: int, lang: str | None = None, pages: int = 1,
                    min_score: int = 100, max_score: int = 100) -> list[dict]:
        """List submissions of a problem (login required).

        Each row: id, problem_id, submitter, language, score, time, cells.
        """
        self.require_login()
        out, seen = [], set()
        for page in range(1, pages + 1):
            params = {"problem_id": pid, "page": page,
                      "min_score": min_score, "max_score": max_score}
            if lang:
                params["language"] = lang
            r = self._get("/submissions", params=params)
            for tr in re.findall(r"<tr[^>]*>([\s\S]*?)</tr>", r.text):
                m = re.search(r'href="/submission/(\d+)"', tr)
                if not m:
                    continue
                sid = int(m.group(1))
                if sid in seen:
                    continue
                seen.add(sid)
                cells = [_strip_tags(c) for c in re.findall(r"<td[^>]*>([\s\S]*?)</td>", tr)]
                out.append({"id": sid, "problem_id": pid, "cells": cells})
            if page < pages:
                time.sleep(POLITE_DELAY)
        return out

    def submission_source(self, sid: int) -> dict:
        """Fetch a submission's source + metadata (login required)."""
        self.require_login()
        r = self._get(f"/submission/{sid}")
        m = re.search(r'<pre><code class="([^"]*)">([\s\S]*?)</code></pre>', r.text)
        if not m:
            raise UOJError(f"no source block on /submission/{sid} "
                           "(not logged in, or hidden submission)")
        lang = m.group(1)
        if "-" in lang:
            lang = lang.split("-")[-1]
        hackable = "form-hack" in r.text
        return {
            "id": sid,
            "language": lang,
            "source": html_mod.unescape(m.group(2)),
            "hackable": hackable,  # score==100 and problem hackable
        }

    # ---- submitting hacks ----------------------------------------------

    def submit_hack(self, submission_id: int, input_text: str,
                    use_formatter: bool = True) -> int:
        """Submit a hack against a submission; returns the new hack id.

        Field names differ between the live uoj.ac (newer, uses a
        source-code widget named `hack_hack_input_*`) and the open-source
        UOJ-System (`input_*`), so we probe the form first.
        """
        self.require_login()
        path = f"/submission/{submission_id}"
        page = self._get(path).text
        token_m = re.search(r'name="_token" value="([0-9A-Za-z]{60})"', page)
        if not token_m:
            raise UOJError(f"no hack form / CSRF token on {path}")
        token = token_m.group(1)
        if "form-group-hack_hack_input" in page or "source_code_form_group('hack_hack_input'" in page:
            fields = {                                               # live uoj.ac form
                "hack_hack_input_upload_type": "editor",
                "hack_hack_input_language": "plain:direct",
                "hack_hack_input_editor": input_text,
            }
            if use_formatter:
                fields["format_input_file"] = "on"
        elif "text_file_form_group('input'" in page or 'id="form-group-input"' in page:
            fields = {                                               # open-source UOJ form
                "input_upload_type": "editor",
                "input_editor": input_text,
            }
            if use_formatter:
                fields["use_formatter"] = "on"
        else:
            raise UOJError(f"no hackable form on {path} "
                           "(submission not AC, or problem not hackable)")
        fields["_token"] = token
        fields["submit-hack"] = "hack"

        r = self._post(path, data=fields, allow_redirects=False)
        if r.status_code != 302 or "/hacks" not in (r.headers.get("Location") or ""):
            # error pages render a message page (200) instead of redirecting
            m = re.search(r'<div class="uoj-content">([\s\S]{0,400}?)</div>', r.text)
            msg = _strip_tags(m.group(1)) if m else r.text[:200]
            raise UOJError(f"hack submission rejected (HTTP {r.status_code}): {msg}")
        # the redirect lands on /hacks; our hack is the newest row by me
        feed = self.feed(hacker=self.username, pages=1)
        if not feed:
            raise UOJError("hack submitted but not found on the feed — check manually")
        hack_id = feed[0]["hack_id"]
        print(f"hack #{hack_id} submitted against submission #{submission_id}")
        return hack_id

    def hack_status(self, hack_id: int) -> dict:
        r = self._get(f"/hack/{hack_id}")
        rows = self._parse_feed_rows(r.text)
        if not rows:
            raise UOJError(f"hack {hack_id} not found / not visible")
        row = rows[0]
        result = row["cells"][5] if len(row["cells"]) > 5 else ""
        return {"hack_id": hack_id, "result": result, **row}

    def wait_for_result(self, hack_id: int, timeout: int = 600,
                        interval: int = 10) -> str:
        """Poll a hack until it is judged; returns the result string."""
        deadline = time.time() + timeout
        while time.time() < deadline:
            st = self.hack_status(hack_id)
            res = st["result"]
            if res and res not in ("", "Waiting", "Judging", "Judged", "Pending"):
                return res
            print(f"  hack #{hack_id}: {res or 'pending'}", file=sys.stderr)
            time.sleep(interval)
        raise UOJError(f"timed out waiting for hack {hack_id}")


def _strip_tags_keep_ws(s: str) -> str:
    s = re.sub(r"<[^>]+>", "", s)
    s = html_mod.unescape(s)
    return re.sub(r"\n{3,}", "\n\n", s)


# ---- CLI ---------------------------------------------------------------

def _load_creds(args) -> tuple[str, str]:
    if args.username and args.password:
        return args.username, args.password
    if CRED_FILE.exists():
        d = json.loads(CRED_FILE.read_text())
        return d["username"], d["password"]
    raise UOJError("no credentials: pass --username/--password or create cred.json")


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)

    sp = sub.add_parser("login", help="log in (creds from cred.json)")
    sp.add_argument("--username", default=None, help="override cred.json username")
    sp.add_argument("--password", default=None, help="override cred.json password")
    sub.add_parser("whoami", help="print logged-in user")

    sp = sub.add_parser("feed", help="dump the hack feed")
    sp.add_argument("--status", type=int, default=None, help="1=success 2=fail")
    sp.add_argument("--hacker", default=None)
    sp.add_argument("--owner", default=None)
    sp.add_argument("--pages", type=int, default=1)
    sp.add_argument("--json", action="store_true")

    sp = sub.add_parser("problem", help="fetch problem statement")
    sp.add_argument("pid", type=int)
    sp.add_argument("--save", metavar="DIR", default=None,
                    help="write statement.md into this problem dir")

    sp = sub.add_parser("submissions", help="list AC submissions (login required)")
    sp.add_argument("pid", type=int)
    sp.add_argument("--lang", default=None, help="e.g. c++")
    sp.add_argument("--pages", type=int, default=1)
    sp.add_argument("--json", action="store_true")

    sp = sub.add_parser("source", help="fetch submission source")
    sp.add_argument("sid", type=int)
    sp.add_argument("--out", default=None, help="write source to file")

    sp = sub.add_parser("hack", help="submit a hack against a submission")
    sp.add_argument("sid", type=int, help="target submission id (must be AC)")
    sp.add_argument("--input", required=True, help="input file")
    sp.add_argument("--no-formatter", action="store_true")
    sp.add_argument("--wait", type=int, default=0,
                    help="poll up to this many seconds for the verdict")

    sp = sub.add_parser("myhacks", help="list my hacks")
    sp.add_argument("--pages", type=int, default=1)

    sp = sub.add_parser("status", help="show a hack's result")
    sp.add_argument("hack_id", type=int)
    sp.add_argument("--wait", type=int, default=0,
                    help="poll up to this many seconds for the verdict")

    args = p.parse_args()
    c = UOJClient()

    if args.cmd == "login":
        u, pw = _load_creds(args)
        c.login(u, pw)
    elif args.cmd == "whoami":
        if not c.logged_in():
            print("not logged in")
            sys.exit(1)
        print(c.username or "(session restored)")
    elif args.cmd == "feed":
        for row in c.feed(args.status, args.hacker, args.owner, args.pages):
            if args.json:
                print(json.dumps(row, ensure_ascii=False))
            else:
                cells = row["cells"]
                print(f"#{row['hack_id']:>6} sub#{row['submission_id']:<7} "
                      f"p{row['problem_id']:<5} {cells[5] if len(cells) > 5 else '':<10} "
                      f"by {cells[3] if len(cells) > 3 else '?'}")
    elif args.cmd == "problem":
        info = c.problem(args.pid)
        text = f"# {info['id']}. {info['title']}\n\n{info['statement']}\n"
        if args.save:
            out = Path(args.save) / "statement.md"
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(text)
            print(f"saved {out}")
        else:
            print(text)
    elif args.cmd == "submissions":
        for row in c.submissions(args.pid, args.lang, args.pages):
            if args.json:
                print(json.dumps(row, ensure_ascii=False))
            else:
                cells = " | ".join(row["cells"])
                print(f"#{row['id']}: {cells}")
    elif args.cmd == "source":
        info = c.submission_source(args.sid)
        if args.out:
            Path(args.out).parent.mkdir(parents=True, exist_ok=True)
            Path(args.out).write_text(info["source"])
            print(f"saved {args.out} ({info['language']}, hackable={info['hackable']})")
        else:
            print(info["source"])
    elif args.cmd == "hack":
        data = Path(args.input).read_text()
        hack_id = c.submit_hack(args.sid, data, use_formatter=not args.no_formatter)
        if args.wait:
            print("waiting for verdict ...")
            print("RESULT:", c.wait_for_result(hack_id, timeout=args.wait))
    elif args.cmd == "myhacks":
        c.require_login()
        for row in c.feed(hacker=c.username, pages=args.pages):
            cells = row["cells"]
            print(f"#{row['hack_id']} -> submission {row['submission_id']}: "
                  f"{cells[5] if len(cells) > 5 else '?'}")
    elif args.cmd == "status":
        if args.wait:
            print("RESULT:", c.wait_for_result(args.hack_id, timeout=args.wait))
        else:
            st = c.hack_status(args.hack_id)
            print(json.dumps(st, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()
