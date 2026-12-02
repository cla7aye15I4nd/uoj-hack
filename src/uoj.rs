use anyhow::{Context, Result, anyhow, bail};
use hmac::{Hmac, Mac};
use md5::Md5;
use regex::Regex;
use reqwest::blocking::{Client, Response};
use reqwest::header::{COOKIE, HeaderMap, HeaderValue, SET_COOKIE, USER_AGENT};
use reqwest::redirect::Policy;
use serde::{Deserialize, Serialize};
use std::collections::BTreeMap;
use std::fs;
use std::os::unix::fs::PermissionsExt;
use std::path::{Path, PathBuf};
use std::thread;
use std::time::Duration;

use crate::parse::{
    HackDetailRecord, HackIndexRow, ProblemRecord, html_unescape, parse_feed_rows, parse_hack_page,
    parse_problem_page, strip_tags,
};

pub const BASE: &str = "https://uoj.ac";
const UA: &str = "Mozilla/5.0 (X11; Linux x86_64) uoj-hack-rs/0.2";

type HmacMd5 = Hmac<Md5>;

#[derive(Debug, Clone, Serialize, Deserialize, Default)]
struct SessionFile {
    cookies: BTreeMap<String, String>,
    username: Option<String>,
}

#[derive(Debug, Deserialize)]
struct CredFile {
    username: String,
    password: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SubmissionListRow {
    pub id: u64,
    pub problem_id: u64,
    pub cells: Vec<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SubmissionSource {
    pub id: u64,
    pub language: String,
    pub source: String,
    pub hackable: bool,
}

#[derive(Clone)]
pub struct UojClient {
    http: Client,
    http_no_redir: Client,
    cookies: BTreeMap<String, String>,
    pub username: Option<String>,
    root: PathBuf,
    session_file: PathBuf,
}

impl UojClient {
    pub fn new(root: PathBuf) -> Result<Self> {
        let mut headers = HeaderMap::new();
        headers.insert(USER_AGENT, HeaderValue::from_static(UA));
        let http = Client::builder()
            .default_headers(headers.clone())
            .timeout(Duration::from_secs(25))
            .build()?;
        let http_no_redir = Client::builder()
            .default_headers(headers)
            .redirect(Policy::none())
            .timeout(Duration::from_secs(25))
            .build()?;

        let session_file = root.join(".uoj_session.json");
        let mut cookies = BTreeMap::new();
        let mut username = None;
        if session_file.exists() {
            if let Ok(txt) = fs::read_to_string(&session_file) {
                if let Ok(sf) = serde_json::from_str::<SessionFile>(&txt) {
                    cookies = sf.cookies;
                    username = sf.username;
                }
            }
        }

        Ok(Self {
            http,
            http_no_redir,
            cookies,
            username,
            root,
            session_file,
        })
    }

    fn cookie_header(&self) -> Option<String> {
        if self.cookies.is_empty() {
            return None;
        }
        let s = self
            .cookies
            .iter()
            .map(|(k, v)| format!("{}={}", k, v))
            .collect::<Vec<_>>()
            .join("; ");
        Some(s)
    }

    fn absorb_cookies(&mut self, resp: &Response) {
        let mut changed = false;
        for val in resp.headers().get_all(SET_COOKIE) {
            if let Ok(s) = val.to_str() {
                if let Some(pair) = s.split(';').next() {
                    if let Some((k, v)) = pair.split_once('=') {
                        let k = k.trim().to_string();
                        let v = v.trim().to_string();
                        if self.cookies.get(&k).map(|x| x.as_str()) != Some(&v) {
                            self.cookies.insert(k, v);
                            changed = true;
                        }
                    }
                }
            }
        }
        if changed {
            let _ = self.save_session();
        }
    }

    fn save_session(&self) -> Result<()> {
        let sf = SessionFile {
            cookies: self.cookies.clone(),
            username: self.username.clone(),
        };
        let data = serde_json::to_string(&sf)?;
        fs::write(&self.session_file, data)?;
        let _ = fs::set_permissions(&self.session_file, fs::Permissions::from_mode(0o600));
        Ok(())
    }

    pub fn get_raw(&mut self, path: &str, query: &[(&str, String)], allow_redir: bool) -> Result<(u16, String, String)> {
        let url = if path.starts_with("http") {
            path.to_string()
        } else {
            format!("{}{}", BASE, path)
        };
        let client = if allow_redir {
            self.http.clone()
        } else {
            self.http_no_redir.clone()
        };

        for attempt in 0..4u64 {
            let mut req = client.get(&url);
            if !query.is_empty() {
                req = req.query(query);
            }
            if let Some(ch) = self.cookie_header() {
                req = req.header(COOKIE, ch);
            }
            match req.send() {
                Ok(resp) => {
                    let status = resp.status().as_u16();
                    let final_url = resp.url().to_string();
                    self.absorb_cookies(&resp);
                    if matches!(status, 429 | 502 | 503 | 504) && attempt < 3 {
                        thread::sleep(Duration::from_secs(3 * (attempt + 1)));
                        continue;
                    }
                    let body = resp.text().unwrap_or_default();
                    return Ok((status, final_url, body));
                }
                Err(e) => {
                    if attempt == 3 {
                        return Err(anyhow!("GET {} failed: {}", url, e));
                    }
                    thread::sleep(Duration::from_secs(2 * (attempt + 1)));
                }
            }
        }
        bail!("repeated GET failures for {}", url)
    }

    pub fn post_form(
        &mut self,
        path: &str,
        fields: &[(&str, String)],
        allow_redir: bool,
    ) -> Result<(u16, Option<String>, String)> {
        let url = if path.starts_with("http") {
            path.to_string()
        } else {
            format!("{}{}", BASE, path)
        };
        let client = if allow_redir {
            self.http.clone()
        } else {
            self.http_no_redir.clone()
        };
        for attempt in 0..3u64 {
            let mut req = client.post(&url).form(fields);
            if let Some(ch) = self.cookie_header() {
                req = req.header(COOKIE, ch);
            }
            match req.send() {
                Ok(resp) => {
                    let status = resp.status().as_u16();
                    let loc = resp
                        .headers()
                        .get("location")
                        .and_then(|v| v.to_str().ok())
                        .map(|s| s.to_string());
                    self.absorb_cookies(&resp);
                    if matches!(status, 429 | 502 | 503 | 504) && attempt < 2 {
                        thread::sleep(Duration::from_secs(3 * (attempt + 1)));
                        continue;
                    }
                    let body = resp.text().unwrap_or_default();
                    return Ok((status, loc, body));
                }
                Err(e) => {
                    if attempt == 2 {
                        return Err(anyhow!("POST {} failed: {}", url, e));
                    }
                    thread::sleep(Duration::from_secs(2 * (attempt + 1)));
                }
            }
        }
        bail!("repeated POST failures for {}", url)
    }

    pub fn logged_in(&mut self) -> Result<bool> {
        let (status, _, _) = self.get_raw("/login", &[], false)?;
        Ok(status == 302)
    }

    pub fn login(&mut self, username: &str, password: &str) -> Result<()> {
        let (_, _, page) = self.get_raw("/login", &[], true)?;
        let re_tok = Regex::new(r#"_token\s*:\s*"([0-9A-Za-z]{60})""#)?;
        let re_salt = Regex::new(r#"md5\(\$\('#input-password'\)\.val\(\),\s*"([^"]+)"\)"#)?;
        let token = re_tok
            .captures(&page)
            .ok_or_else(|| anyhow!("could not parse _token from /login"))?[1]
            .to_string();
        let salt = re_salt
            .captures(&page)
            .ok_or_else(|| anyhow!("could not parse client salt from /login"))?[1]
            .to_string();

        let mut mac = HmacMd5::new_from_slice(salt.as_bytes())?;
        mac.update(password.as_bytes());
        let pw_hex = hex::encode(mac.finalize().into_bytes());

        let fields = [
            ("_token", token),
            ("login", String::new()),
            ("username", username.to_string()),
            ("password", pw_hex),
        ];
        let (_, _, resp_body) = self.post_form("/login", &fields, true)?;
        if resp_body.trim() != "ok" {
            bail!("login failed: {:?}", resp_body.trim());
        }
        self.username = Some(username.to_string());
        self.save_session()?;
        Ok(())
    }

    pub fn login_from_cred_file(&mut self) -> Result<()> {
        let p = self.root.join("cred.json");
        let txt = fs::read_to_string(&p)
            .with_context(|| format!("failed to read credentials from {}", p.display()))?;
        let cred: CredFile = serde_json::from_str(&txt)?;
        self.login(&cred.username, &cred.password)
    }

    pub fn ensure_logged_in(&mut self) -> Result<()> {
        if self.logged_in()? {
            return Ok(());
        }
        self.login_from_cred_file()
    }

    pub fn feed(
        &mut self,
        status: Option<u8>,
        hacker: Option<&str>,
        owner: Option<&str>,
        pages: u32,
        delay: Duration,
    ) -> Result<Vec<HackIndexRow>> {
        let mut out = Vec::new();
        for page in 1..=pages {
            let mut q = vec![("page", page.to_string())];
            if let Some(st) = status {
                q.push(("status", st.to_string()));
            }
            if let Some(h) = hacker {
                q.push(("hacker", h.to_string()));
            }
            if let Some(o) = owner {
                q.push(("owner", o.to_string()));
            }
            let (_, _, body) = self.get_raw("/hacks", &q, true)?;
            let rows = parse_feed_rows(&body);
            if rows.is_empty() {
                break;
            }
            out.extend(rows);
            if page < pages {
                thread::sleep(delay);
            }
        }
        Ok(out)
    }

    pub fn fetch_problem(&mut self, pid: u64) -> Result<ProblemRecord> {
        let (status, _, body) = self.get_raw(&format!("/problem/{}", pid), &[], true)?;
        Ok(parse_problem_page(pid, &body, status))
    }

    pub fn fetch_hack(&mut self, hid: u64) -> Result<HackDetailRecord> {
        let (mut status, mut final_url, mut body) =
            self.get_raw(&format!("/hack/{}", hid), &[], true)?;
        if final_url.contains("/login") && body.contains("input-password") {
            self.ensure_logged_in()?;
            let res = self.get_raw(&format!("/hack/{}", hid), &[], true)?;
            status = res.0;
            final_url = res.1;
            body = res.2;
            let _ = final_url;
        }
        Ok(parse_hack_page(hid, &body, status))
    }

    fn parse_submission_rows(html: &str, fixed_pid: Option<u64>) -> Result<Vec<SubmissionListRow>> {
        let re_tr = Regex::new(r"(?s)<tr[^>]*>(.*?)</tr>")?;
        let re_sid = Regex::new(r#"href="/submission/(\d+)""#)?;
        let re_pid = Regex::new(r#"href="(?:https?://uoj\.ac)?/problem/(\d+)""#)?;
        let re_td = Regex::new(r"(?s)<td[^>]*>(.*?)</td>")?;

        let mut out = Vec::new();
        let mut seen = std::collections::HashSet::new();
        for tr in re_tr.captures_iter(html) {
            let row = &tr[1];
            let Some(sm) = re_sid.captures(row) else {
                continue;
            };
            let sid: u64 = sm[1].parse()?;
            if !seen.insert(sid) {
                continue;
            }
            let problem_id = if let Some(p) = fixed_pid {
                p
            } else if let Some(pm) = re_pid.captures(row) {
                pm[1].parse().unwrap_or(0)
            } else {
                0
            };
            let cells = re_td
                .captures_iter(row)
                .map(|c| strip_tags(&c[1]))
                .collect();
            out.push(SubmissionListRow {
                id: sid,
                problem_id,
                cells,
            });
        }
        Ok(out)
    }

    pub fn submissions_page(
        &mut self,
        pid: u64,
        lang: Option<&str>,
        page: u32,
        min_score: u32,
        max_score: u32,
    ) -> Result<Vec<SubmissionListRow>> {
        self.ensure_logged_in()?;
        let mut q = vec![
            ("problem_id", pid.to_string()),
            ("page", page.to_string()),
            ("min_score", min_score.to_string()),
            ("max_score", max_score.to_string()),
        ];
        if let Some(l) = lang {
            q.push(("language", l.to_string()));
        }
        let (_, _, body) = self.get_raw("/submissions", &q, true)?;
        Self::parse_submission_rows(&body, Some(pid))
    }

    pub fn submissions_global_page(
        &mut self,
        page: u32,
        min_score: u32,
        max_score: u32,
    ) -> Result<Vec<SubmissionListRow>> {
        self.ensure_logged_in()?;
        let q = vec![
            ("page", page.to_string()),
            ("min_score", min_score.to_string()),
            ("max_score", max_score.to_string()),
        ];
        let (_, _, body) = self.get_raw("/submissions", &q, true)?;
        Self::parse_submission_rows(&body, None)
    }

    pub fn submissions(
        &mut self,
        pid: u64,
        lang: Option<&str>,
        pages: u32,
        min_score: u32,
        max_score: u32,
        delay: Duration,
    ) -> Result<Vec<SubmissionListRow>> {
        self.ensure_logged_in()?;
        let mut out = Vec::new();
        let mut seen = std::collections::HashSet::new();
        for page in 1..=pages {
            for r in self.submissions_page(pid, lang, page, min_score, max_score)? {
                if seen.insert(r.id) {
                    out.push(r);
                }
            }
            if page < pages {
                thread::sleep(delay);
            }
        }
        Ok(out)
    }

    pub fn submission_source(&mut self, sid: u64) -> Result<SubmissionSource> {
        self.ensure_logged_in()?;
        let (_, _, body) = self.get_raw(&format!("/submission/{}", sid), &[], true)?;
        let re_code = Regex::new(r#"(?s)<pre><code class="([^"]*)">(.*?)</code></pre>"#)?;
        let caps = re_code
            .captures(&body)
            .ok_or_else(|| anyhow!("no source block on /submission/{}", sid))?;
        let raw_lang = &caps[1];
        let language = raw_lang.rsplit('-').next().unwrap_or(raw_lang).to_string();
        let source = html_unescape(&caps[2]);
        let hackable = body.contains("form-hack");
        Ok(SubmissionSource {
            id: sid,
            language,
            source,
            hackable,
        })
    }

    pub fn inspect_hack_form(&mut self, submission_id: u64) -> Result<Vec<(String, String)>> {
        self.ensure_logged_in()?;
        let path = format!("/submission/{}", submission_id);
        let (_, _, page) = self.get_raw(&path, &[], true)?;
        let re_sel = Regex::new(r#"(?s)<select[^>]*name="hack_hack_input_language"[^>]*>(.*?)</select>"#)?;
        let mut opts = Vec::new();
        if let Some(cap) = re_sel.captures(&page) {
            let re_opt = Regex::new(r#"(?s)<option[^>]*value="([^"]*)"[^>]*>(.*?)</option>"#)?;
            for m in re_opt.captures_iter(&cap[1]) {
                opts.push((m[1].to_string(), strip_tags(&m[2])));
            }
        }
        // Also check input_upload_type options / size hints
        let re_lbl = Regex::new(r#"(?s)<form[^>]*id="form-hack"[^>]*>(.*?)</form>"#)?;
        if let Some(cap) = re_lbl.captures(&page) {
            for line in strip_tags(&cap[1]).lines() {
                let s = line.trim();
                if !s.is_empty() && (s.contains("KB") || s.contains("MB") || s.contains("生成器") || s.contains("大小") || s.contains("字节")) {
                    opts.push(("_hint".to_string(), s.to_string()));
                }
            }
        }
        let re_js = Regex::new(r#"source_code_form_group\('hack_hack_input'[^\n]*"#)?;
        if let Some(m) = re_js.find(&page) {
            opts.push(("js_call".to_string(), m.as_str().to_string()));
        }
        Ok(opts)
    }

    pub fn submit_hack(
        &mut self,
        submission_id: u64,
        input_text: &str,
        language: &str,
        use_formatter: bool,
    ) -> Result<u64> {
        self.ensure_logged_in()?;
        let path = format!("/submission/{}", submission_id);
        let (_, _, page) = self.get_raw(&path, &[], true)?;
        let re_tok = Regex::new(r#"name="_token" value="([0-9A-Za-z]{60})""#)?;
        let token = re_tok
            .captures(&page)
            .ok_or_else(|| anyhow!("no hack form / CSRF token on {}", path))?[1]
            .to_string();

        let mut fields: Vec<(&str, String)> = Vec::new();
        if page.contains("form-group-hack_hack_input")
            || page.contains("source_code_form_group('hack_hack_input'")
        {
            fields.push(("hack_hack_input_upload_type", "editor".to_string()));
            fields.push(("hack_hack_input_language", language.to_string()));
            fields.push(("hack_hack_input_editor", input_text.to_string()));
            if use_formatter {
                fields.push(("format_input_file", "on".to_string()));
            }
        } else if page.contains("text_file_form_group('input'")
            || page.contains("id=\"form-group-input\"")
        {
            fields.push(("input_upload_type", "editor".to_string()));
            fields.push(("input_editor", input_text.to_string()));
            if use_formatter {
                fields.push(("use_formatter", "on".to_string()));
            }
        } else {
            bail!("no hackable form on {}", path);
        }
        fields.push(("_token", token));
        fields.push(("submit-hack", "hack".to_string()));

        let (status, loc, body) = self.post_form(&path, &fields, false)?;
        let redir_ok = status == 302 && loc.as_deref().unwrap_or("").contains("/hacks");
        if !redir_ok {
            bail!(
                "hack submission rejected (HTTP {}): {}",
                status,
                strip_tags(&body).chars().take(240).collect::<String>()
            );
        }
        let user = self.username.clone();
        let feed = self.feed(None, user.as_deref(), None, 1, Duration::from_millis(500))?;
        let hid = feed
            .first()
            .ok_or_else(|| anyhow!("hack submitted but not found on feed"))?
            .hack_id;
        Ok(hid)
    }

    pub fn submissions_recent(&mut self, pid: u64) -> Result<Vec<SubmissionListRow>> {
        self.ensure_logged_in()?;
        let re_tr = Regex::new(r"(?s)<tr[^>]*>(.*?)</tr>")?;
        let re_sid = Regex::new(r#"href="/submission/(\d+)""#)?;
        let re_td = Regex::new(r"(?s)<td[^>]*>(.*?)</td>")?;

        let q = vec![
            ("problem_id", pid.to_string()),
            ("page", "1".to_string()),
        ];
        let (_, _, body) = self.get_raw("/submissions", &q, true)?;
        let mut out = Vec::new();
        let mut seen = std::collections::HashSet::new();
        for tr in re_tr.captures_iter(&body) {
            let row = &tr[1];
            let Some(sm) = re_sid.captures(row) else {
                continue;
            };
            let sid: u64 = sm[1].parse()?;
            if !seen.insert(sid) {
                continue;
            }
            let cells = re_td
                .captures_iter(row)
                .map(|c| strip_tags(&c[1]))
                .collect();
            out.push(SubmissionListRow {
                id: sid,
                problem_id: pid,
                cells,
            });
        }
        Ok(out)
    }

    pub fn hacks_for_problem(&mut self, pid: u64, pages: u32) -> Result<Vec<HackIndexRow>> {
        let mut out = Vec::new();
        for page in 1..=pages {
            let q = vec![
                ("problem_id", pid.to_string()),
                ("page", page.to_string()),
            ];
            let (_, _, body) = self.get_raw("/hacks", &q, true)?;
            let rows = parse_feed_rows(&body);
            if rows.is_empty() {
                break;
            }
            out.extend(rows);
            if page < pages {
                thread::sleep(Duration::from_millis(400));
            }
        }
        Ok(out)
    }

    pub fn is_problem_idle(&mut self, pid: u64) -> Result<(bool, String)> {
        fn is_busy_status(s: &str) -> bool {
            let low = s.trim().to_ascii_lowercase();
            low.is_empty()
                || low.contains("waiting")
                || low.contains("judging")
                || low.contains("pending")
                || low.contains("rejudging")
                || low.contains("compiling")
        }

        for row in self.hacks_for_problem(pid, 1)? {
            if row.result.as_deref().map(is_busy_status).unwrap_or(true) {
                return Ok((
                    false,
                    format!(
                        "ongoing hack #{} ({})",
                        row.hack_id,
                        row.result.unwrap_or_default()
                    ),
                ));
            }
        }
        for row in self.submissions_recent(pid)? {
            if let Some(cell) = row.cells.get(3) {
                if is_busy_status(cell) {
                    return Ok((
                        false,
                        format!("ongoing submission #{} ({})", row.id, cell),
                    ));
                }
            }
        }
        Ok((true, "idle".to_string()))
    }

    pub fn root(&self) -> &Path {
        &self.root
    }
}
