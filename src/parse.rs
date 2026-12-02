use chrono::Utc;
use regex::Regex;
use serde::{Deserialize, Serialize};
use std::sync::LazyLock;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ProblemIndexRow {
    pub id: u64,
    pub title: String,
    pub zan: Option<i64>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct SamplePair {
    pub input: Option<String>,
    pub output: Option<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ProblemRecord {
    pub id: u64,
    #[serde(default)]
    pub title: String,
    #[serde(default)]
    pub url: String,
    #[serde(default)]
    pub status_code: u16,
    #[serde(default)]
    pub error: Option<String>,
    #[serde(default)]
    pub zan: Option<i64>,
    #[serde(default)]
    pub has_attachment: bool,
    #[serde(default)]
    pub attachment_url: Option<String>,
    #[serde(default)]
    pub time_limit: Option<String>,
    #[serde(default)]
    pub memory_limit: Option<String>,
    #[serde(default)]
    pub problem_type: String,
    #[serde(default)]
    pub samples: Vec<SamplePair>,
    #[serde(default)]
    pub statement_md: String,
    #[serde(default)]
    pub statement_html: String,
    #[serde(default)]
    pub fetched_at: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct HackIndexRow {
    pub hack_id: u64,
    pub submission_id: u64,
    pub problem_id: Option<u64>,
    pub problem_title: Option<String>,
    pub hacker: Option<String>,
    pub owner: Option<String>,
    pub result: Option<String>,
    pub submit_time: Option<String>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct ExtraTestInfo {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub verdict: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub time_ms: Option<serde_json::Value>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub memory_kb: Option<serde_json::Value>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub input: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub input_truncated: Option<bool>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub output: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub result: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub raw_detail: Option<String>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct SubmissionInfo {
    #[serde(skip_serializing_if = "Option::is_none")]
    pub submission_id: Option<u64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub owner: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub score: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub time: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub memory: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub language: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub file_size: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub submit_time: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub judge_time: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    pub code_lang: Option<String>,
    pub source: Option<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct HackDetailRecord {
    pub hack_id: u64,
    #[serde(default)]
    pub status_code: u16,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub error: Option<String>,
    #[serde(default)]
    pub fetched_at: String,
    #[serde(default)]
    pub submission_id: Option<u64>,
    #[serde(default)]
    pub problem_id: Option<u64>,
    #[serde(default)]
    pub problem_title: Option<String>,
    #[serde(default)]
    pub hacker: Option<String>,
    #[serde(default)]
    pub owner: Option<String>,
    #[serde(default)]
    pub hacker_rating: Option<i64>,
    #[serde(default)]
    pub owner_rating: Option<i64>,
    #[serde(default)]
    pub result: Option<String>,
    #[serde(default)]
    pub success: Option<i64>,
    #[serde(default)]
    pub submit_time: Option<String>,
    #[serde(default)]
    pub judge_time: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub hack_input_panel: Option<String>,
    #[serde(default)]
    pub extra_test: ExtraTestInfo,
    #[serde(default)]
    pub submission: SubmissionInfo,
}

pub fn now_iso() -> String {
    Utc::now().to_rfc3339()
}

pub fn html_unescape(input: &str) -> String {
    if !input.contains('&') {
        return input.to_string();
    }
    let bytes = input.as_bytes();
    let mut out = String::with_capacity(input.len());
    let mut i = 0;
    while i < bytes.len() {
        if bytes[i] == b'&' {
            if let Some(rel_semi) = input[i..].find(';') {
                if rel_semi > 1 && rel_semi <= 12 {
                    let ent = &input[i + 1..i + rel_semi];
                    let decoded = match ent {
                        "lt" => Some("<".to_string()),
                        "gt" => Some(">".to_string()),
                        "amp" => Some("&".to_string()),
                        "quot" => Some("\"".to_string()),
                        "apos" => Some("'".to_string()),
                        "nbsp" => Some(" ".to_string()),
                        s if s.starts_with("#x") || s.starts_with("#X") => {
                            u32::from_str_radix(&s[2..], 16)
                                .ok()
                                .and_then(char::from_u32)
                                .map(|c| c.to_string())
                        }
                        s if s.starts_with('#') => s[1..]
                            .parse::<u32>()
                            .ok()
                            .and_then(char::from_u32)
                            .map(|c| c.to_string()),
                        _ => None,
                    };
                    if let Some(rep) = decoded {
                        out.push_str(&rep);
                        i += rel_semi + 1;
                        continue;
                    }
                }
            }
        }
        let ch = input[i..].chars().next().unwrap();
        out.push(ch);
        i += ch.len_utf8();
    }
    out
}

static RE_TAGS: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"<[^>]+>").unwrap());
static RE_WS: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"\s+").unwrap());
static RE_TR: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?s)<tr[^>]*>(.*?)</tr>").unwrap());
static RE_TD: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?s)<td[^>]*>(.*?)</td>").unwrap());
static RE_TABLE: LazyLock<Regex> =
    LazyLock::new(|| Regex::new(r"(?s)<table[^>]*>(.*?)</table>").unwrap());
static RE_TBODY_TR: LazyLock<Regex> =
    LazyLock::new(|| Regex::new(r"(?s)<tbody>\s*<tr[^>]*>(.*?)</tr>").unwrap());

pub fn strip_tags(s: &str) -> String {
    let no_tags = RE_TAGS.replace_all(s, " ");
    let unesc = html_unescape(&no_tags);
    RE_WS.replace_all(&unesc, " ").trim().to_string()
}

pub fn html_to_markdown(frag: &str) -> String {
    if frag.is_empty() {
        return String::new();
    }
    static RE_PRE: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<pre[^>]*>(.*?)</pre>").unwrap());
    static RE_CODE_TAG: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?i)</?code[^>]*>").unwrap());
    static RE_H1: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<h1[^>]*>(.*?)</h1>").unwrap());
    static RE_H2: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<h2[^>]*>(.*?)</h2>").unwrap());
    static RE_H3: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<h3[^>]*>(.*?)</h3>").unwrap());
    static RE_H4: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<h4[^>]*>(.*?)</h4>").unwrap());
    static RE_INLINE_CODE: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<code[^>]*>(.*?)</code>").unwrap());
    static RE_STRONG: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?is)<(?:strong|b)[^>]*>(.*?)</(?:strong|b)>").unwrap());
    static RE_LI_OPEN: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?i)<li[^>]*>").unwrap());
    static RE_LI_CLOSE: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?i)</li>").unwrap());
    static RE_CELL: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?i)<t[hd][^>]*>").unwrap());
    static RE_TR_CLOSE: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?i)</tr>").unwrap());
    static RE_BLOCK_CLOSE: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?i)</(?:p|div|blockquote|ul|ol|table)>").unwrap());
    static RE_BR: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(?i)<(?:br|hr)\s*/?>").unwrap());
    static RE_TRAIL_SP: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"[ \t]+\n").unwrap());
    static RE_MULTI_NL: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"\n{3,}").unwrap());

    let mut pre_blocks = Vec::new();
    let s = RE_PRE.replace_all(frag, |caps: &regex::Captures| {
        let inner = RE_CODE_TAG.replace_all(&caps[1], "");
        let clean = html_unescape(&inner)
            .trim_matches(|c| c == '\r' || c == '\n')
            .to_string();
        let idx = pre_blocks.len();
        pre_blocks.push(format!("\n```\n{}\n```\n", clean));
        format!("\n@@PRE_BLOCK_{}@@\n", idx)
    });

    let s = RE_H1.replace_all(&s, |c: &regex::Captures| {
        format!("\n\n# {}\n\n", strip_tags(&c[1]))
    });
    let s = RE_H2.replace_all(&s, |c: &regex::Captures| {
        format!("\n\n## {}\n\n", strip_tags(&c[1]))
    });
    let s = RE_H3.replace_all(&s, |c: &regex::Captures| {
        format!("\n\n### {}\n\n", strip_tags(&c[1]))
    });
    let s = RE_H4.replace_all(&s, |c: &regex::Captures| {
        format!("\n\n#### {}\n\n", strip_tags(&c[1]))
    });
    let s = RE_INLINE_CODE.replace_all(&s, |c: &regex::Captures| {
        format!("`{}`", html_unescape(&c[1]))
    });
    let s = RE_STRONG.replace_all(&s, |c: &regex::Captures| format!("**{}**", c[1].trim()));
    let s = RE_LI_OPEN.replace_all(&s, "\n- ");
    let s = RE_LI_CLOSE.replace_all(&s, "");
    let s = RE_CELL.replace_all(&s, " | ");
    let s = RE_TR_CLOSE.replace_all(&s, " |\n");
    let s = RE_BLOCK_CLOSE.replace_all(&s, "\n\n");
    let s = RE_BR.replace_all(&s, "\n");
    let s = RE_TAGS.replace_all(&s, "");
    let mut out = html_unescape(&s);
    for (idx, blk) in pre_blocks.iter().enumerate() {
        out = out.replace(&format!("@@PRE_BLOCK_{}@@", idx), blk);
    }
    let out = RE_TRAIL_SP.replace_all(&out, "\n");
    let out = RE_MULTI_NL.replace_all(&out, "\n\n");
    out.trim().to_string()
}

pub fn parse_active_last_page(html: &str) -> u32 {
    static RE_ACTIVE: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"<li class="active"><a[^>]*>(\d+)</a></li>"#).unwrap());
    static RE_PAGE: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"page=(\d+)").unwrap());
    if let Some(c) = RE_ACTIVE.captures(html) {
        if let Ok(n) = c[1].parse::<u32>() {
            return n;
        }
    }
    RE_PAGE
        .captures_iter(html)
        .filter_map(|c| c[1].parse::<u32>().ok())
        .max()
        .unwrap_or(1)
}

pub fn parse_problems_page(html: &str) -> Vec<ProblemIndexRow> {
    static RE_PLINK: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<a href="(?:https?://uoj\.ac)?/problem/(\d+)">(.*?)</a>"#).unwrap()
    });
    static RE_ZAN: LazyLock<Regex> = LazyLock::new(|| Regex::new(r#"data-cnt="(-?\d+)""#).unwrap());

    let mut out = Vec::new();
    for tr in RE_TR.captures_iter(html) {
        let row = &tr[1];
        if let Some(m) = RE_PLINK.captures(row) {
            let id: u64 = match m[1].parse() {
                Ok(v) => v,
                Err(_) => continue,
            };
            let title = strip_tags(&m[2]);
            let zan = RE_ZAN.captures(row).and_then(|z| z[1].parse::<i64>().ok());
            out.push(ProblemIndexRow { id, title, zan });
        }
    }
    out
}

pub fn extract_samples(stmt_html: &str) -> Vec<SamplePair> {
    static RE_SAMPLE: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"(?is)<h[34][^>]*>\s*(input|output|样例输入[^<]*|样例输出[^<]*)\s*</h[34]>\s*<pre[^>]*>(.*?)</pre>").unwrap()
    });
    static RE_CODE_TAG: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?i)</?code[^>]*>").unwrap());

    let mut samples = Vec::new();
    let mut cur_in: Option<String> = None;
    for c in RE_SAMPLE.captures_iter(stmt_html) {
        let kind = c[1].trim().to_lowercase();
        let body = RE_CODE_TAG.replace_all(&c[2], "");
        let val = html_unescape(&body)
            .trim_matches(|ch| ch == '\r' || ch == '\n')
            .to_string();
        if kind.starts_with("input") || kind.contains("输入") {
            if let Some(prev) = cur_in.take() {
                samples.push(SamplePair {
                    input: Some(prev),
                    output: None,
                });
            }
            cur_in = Some(val);
        } else if kind.starts_with("output") || kind.contains("输出") {
            samples.push(SamplePair {
                input: cur_in.take(),
                output: Some(val),
            });
        }
    }
    if let Some(prev) = cur_in {
        samples.push(SamplePair {
            input: Some(prev),
            output: None,
        });
    }
    samples
}

pub fn parse_problem_page(pid: u64, html: &str, status_code: u16) -> ProblemRecord {
    static RE_TITLE_TAG: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"<title>([^<]*)</title>").unwrap());
    static RE_H1: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h1 class="page-header[^"]*">\s*#(\d+)\.\s*(.*?)\s*</h1>"#).unwrap()
    });
    static RE_ART: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<article class="uoj-article[^>]*>(.*?)</article>"#).unwrap()
    });
    static RE_TAB_STMT: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)id="tab-statement">(.*?)</div>\s*<div class="tab-pane"#).unwrap()
    });
    static RE_ATT: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"href="(/download/problem/\d+/attachment\.zip)""#).unwrap()
    });
    static RE_ZAN: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"data-type="P"[^>]*data-cnt="(-?\d+)""#).unwrap());
    static RE_TL: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?i)(?:时间限制|Time Limit)\**\s*[：:]\s*([^\n<]+)").unwrap());
    static RE_ML: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r"(?i)(?:空间限制|Memory Limit)\**\s*[：:]\s*([^\n<]+)").unwrap()
    });
    static RE_OUT_FILE: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"output\d*\.out").unwrap());

    let title_txt = RE_TITLE_TAG
        .captures(html)
        .map(|c| strip_tags(&c[1]))
        .unwrap_or_default();
    let is_404 = status_code == 404
        || title_txt
            .split_whitespace()
            .take(2)
            .any(|w| w.contains("404"));
    if is_404 {
        return ProblemRecord {
            id: pid,
            title: String::new(),
            url: format!("https://uoj.ac/problem/{}", pid),
            status_code,
            error: Some("not_found".to_string()),
            zan: None,
            has_attachment: false,
            attachment_url: None,
            time_limit: None,
            memory_limit: None,
            problem_type: "unknown".to_string(),
            samples: Vec::new(),
            statement_md: String::new(),
            statement_html: String::new(),
            fetched_at: now_iso(),
        };
    }

    let title = RE_H1
        .captures(html)
        .map(|c| strip_tags(&c[2]))
        .unwrap_or_else(|| format!("problem {}", pid));
    let stmt_html = RE_ART
        .captures(html)
        .or_else(|| RE_TAB_STMT.captures(html))
        .map(|c| c[1].trim().to_string())
        .unwrap_or_default();
    let stmt_md = html_to_markdown(&stmt_html);
    let att_rel = RE_ATT.captures(html).map(|c| c[1].to_string());
    let zan = RE_ZAN.captures(html).and_then(|c| c[1].parse::<i64>().ok());
    let time_limit = RE_TL.captures(&stmt_md).map(|c| c[1].trim().to_string());
    let memory_limit = RE_ML.captures(&stmt_md).map(|c| c[1].trim().to_string());

    let ptype = if stmt_md.contains("提交答案") || RE_OUT_FILE.is_match(html) {
        "submit_answer"
    } else if stmt_md.contains("交互题")
        || stmt_md.contains("交互库")
        || stmt_md.to_lowercase().contains("implementer")
    {
        "interactive"
    } else if stmt_md.contains("通信题") {
        "communication"
    } else {
        "traditional"
    };

    ProblemRecord {
        id: pid,
        title,
        url: format!("https://uoj.ac/problem/{}", pid),
        status_code,
        error: None,
        zan,
        has_attachment: att_rel.is_some(),
        attachment_url: att_rel.map(|r| format!("https://uoj.ac{}", r)),
        time_limit,
        memory_limit,
        problem_type: ptype.to_string(),
        samples: extract_samples(&stmt_html),
        statement_md: stmt_md,
        statement_html: stmt_html,
        fetched_at: now_iso(),
    }
}

pub fn parse_feed_rows(html: &str) -> Vec<HackIndexRow> {
    static RE_HID: LazyLock<Regex> = LazyLock::new(|| Regex::new(r#"href="/hack/(\d+)""#).unwrap());
    static RE_SID: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"href="/submission/(\d+)""#).unwrap());
    static RE_PID: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"href="(?:https?://uoj\.ac)?/problem/(\d+)""#).unwrap());

    let mut out = Vec::new();
    for tr in RE_TR.captures_iter(html) {
        let row = &tr[1];
        let Some(hm) = RE_HID.captures(row) else {
            continue;
        };
        let Some(sm) = RE_SID.captures(row) else {
            continue;
        };
        let hack_id: u64 = match hm[1].parse() {
            Ok(v) => v,
            Err(_) => continue,
        };
        let submission_id: u64 = match sm[1].parse() {
            Ok(v) => v,
            Err(_) => continue,
        };
        let problem_id = RE_PID.captures(row).and_then(|c| c[1].parse::<u64>().ok());
        let cells: Vec<String> = RE_TD
            .captures_iter(row)
            .map(|c| strip_tags(&c[1]))
            .collect();
        out.push(HackIndexRow {
            hack_id,
            submission_id,
            problem_id,
            problem_title: cells.get(2).cloned(),
            hacker: cells.get(3).cloned(),
            owner: cells.get(4).cloned(),
            result: cells.get(5).cloned(),
            submit_time: cells.get(6).cloned(),
        });
    }
    out
}

pub fn parse_hack_page(hid: u64, html: &str, status_code: u16) -> HackDetailRecord {
    static RE_SID: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"href="/submission/(\d+)""#).unwrap());
    static RE_PID_TITLE: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"(?s)/problem/(\d+)">(.*?)</a>"#).unwrap());
    static RE_RATING: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"data-rating="(-?\d+)""#).unwrap());
    static RE_SUCCESS: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"data-success="(-?\d+)""#).unwrap());
    static RE_HI_PANEL: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h4 class="panel-title">hack_input[^<]*</h4>\s*</div>\s*<div class="panel-body">\s*<pre[^>]*>(.*?)</pre>"#).unwrap()
    });
    static RE_CODE_TAG: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r"(?i)</?code[^>]*>").unwrap());
    static RE_ACC: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)id="details_details_accordion"(.*?)</div>\s*</div>\s*<div class="table-responsive""#).unwrap()
    });
    static RE_EXTRA_HDR: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h4 class="panel-title">Extra Test:</h4></div>\s*<div class="col-sm-4">([^<]*)</div>\s*<div class="col-sm-3">([^<]*)</div>\s*<div class="col-sm-3">([^<]*)</div>"#).unwrap()
    });
    static RE_MS: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(-?\d+)\s*ms").unwrap());
    static RE_KB: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"(-?\d+)\s*kb").unwrap());
    static RE_ERR_PRE: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)id="details_details_accordion".{0,600}?<pre[^>]*>(.*?)</pre>"#).unwrap()
    });
    static RE_F_INPUT: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h4 class="bot-buffer-sm">input:</h4>\s*<pre[^>]*>(.*?)</pre>"#).unwrap()
    });
    static RE_F_OUTPUT: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h4 class="bot-buffer-sm">output:</h4>\s*<pre[^>]*>(.*?)</pre>"#)
            .unwrap()
    });
    static RE_F_RESULT: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h4 class="bot-buffer-sm">result:</h4>\s*<pre[^>]*>(.*?)</pre>"#)
            .unwrap()
    });
    static RE_ANS_PANEL: LazyLock<Regex> = LazyLock::new(|| {
        Regex::new(r#"(?s)<h4 class="panel-title">answer</h4>\s*</div>\s*<div class="panel-body">\s*<pre><code class="([^"]*)">(.*?)</code></pre>"#).unwrap()
    });
    static RE_ANY_CODE: LazyLock<Regex> =
        LazyLock::new(|| Regex::new(r#"(?s)<pre><code class="([^"]*)">(.*?)</code></pre>"#).unwrap());

    if status_code == 404 || !html.contains(&format!("/hack/{}", hid)) {
        return HackDetailRecord {
            hack_id: hid,
            status_code,
            error: Some("not_found".to_string()),
            fetched_at: now_iso(),
            submission_id: None,
            problem_id: None,
            problem_title: None,
            hacker: None,
            owner: None,
            hacker_rating: None,
            owner_rating: None,
            result: None,
            success: None,
            submit_time: None,
            judge_time: None,
            hack_input_panel: None,
            extra_test: ExtraTestInfo::default(),
            submission: SubmissionInfo::default(),
        };
    }

    let mut rec = HackDetailRecord {
        hack_id: hid,
        status_code,
        error: None,
        fetched_at: now_iso(),
        submission_id: None,
        problem_id: None,
        problem_title: None,
        hacker: None,
        owner: None,
        hacker_rating: None,
        owner_rating: None,
        result: None,
        success: None,
        submit_time: None,
        judge_time: None,
        hack_input_panel: None,
        extra_test: ExtraTestInfo::default(),
        submission: SubmissionInfo::default(),
    };

    let tables: Vec<&str> = RE_TABLE
        .captures_iter(html)
        .map(|c| c.get(1).unwrap().as_str())
        .collect();

    if let Some(t0) = tables.first() {
        if let Some(tr) = RE_TBODY_TR.captures(t0) {
            let row = &tr[1];
            let cells: Vec<String> = RE_TD
                .captures_iter(row)
                .map(|c| strip_tags(&c[1]))
                .collect();
            rec.submission_id = RE_SID.captures(row).and_then(|c| c[1].parse().ok());
            if let Some(pm) = RE_PID_TITLE.captures(row) {
                rec.problem_id = pm[1].parse().ok();
                rec.problem_title = Some(strip_tags(&pm[2]));
            }
            let ratings: Vec<i64> = RE_RATING
                .captures_iter(row)
                .filter_map(|c| c[1].parse().ok())
                .collect();
            rec.hacker_rating = ratings.first().copied();
            rec.owner_rating = ratings.get(1).copied();
            rec.success = RE_SUCCESS.captures(row).and_then(|c| c[1].parse().ok());
            rec.hacker = cells.get(3).cloned();
            rec.owner = cells.get(4).cloned();
            rec.result = cells.get(5).cloned();
            rec.submit_time = cells.get(6).cloned();
            rec.judge_time = cells.get(7).cloned();
        }
    }

    if let Some(t1) = tables.get(1) {
        if let Some(tr) = RE_TBODY_TR.captures(t1) {
            let cells: Vec<String> = RE_TD
                .captures_iter(&tr[1])
                .map(|c| strip_tags(&c[1]))
                .collect();
            rec.submission = SubmissionInfo {
                submission_id: rec.submission_id,
                owner: cells.get(2).cloned(),
                score: cells.get(3).cloned(),
                time: cells.get(4).cloned(),
                memory: cells.get(5).cloned(),
                language: cells.get(6).cloned(),
                file_size: cells.get(7).cloned(),
                submit_time: cells.get(8).cloned(),
                judge_time: cells.get(9).cloned(),
                code_lang: None,
                source: None,
            };
        }
    }

    if let Some(hi) = RE_HI_PANEL.captures(html) {
        let raw = RE_CODE_TAG.replace_all(&hi[1], "");
        rec.hack_input_panel = Some(
            html_unescape(&raw)
                .trim_matches(|c| c == '\r' || c == '\n')
                .to_string(),
        );
    }

    let acc_html = RE_ACC
        .captures(html)
        .map(|c| c.get(1).unwrap().as_str())
        .unwrap_or(html);

    if let Some(vh) = RE_EXTRA_HDR.captures(acc_html) {
        rec.extra_test.verdict = Some(strip_tags(&vh[1]));
        rec.extra_test.time_ms = RE_MS
            .captures(&vh[2])
            .and_then(|m| m[1].parse::<i64>().ok())
            .map(serde_json::Value::from)
            .or_else(|| Some(serde_json::Value::from(vh[2].trim())));
        rec.extra_test.memory_kb = RE_KB
            .captures(&vh[3])
            .and_then(|m| m[1].parse::<i64>().ok())
            .map(serde_json::Value::from)
            .or_else(|| Some(serde_json::Value::from(vh[3].trim())));
    } else if let Some(em) = RE_ERR_PRE.captures(html) {
        rec.extra_test.raw_detail = Some(html_unescape(&em[1]).trim().to_string());
    }

    let grab = |re: &Regex| -> Option<String> {
        re.captures(acc_html).map(|c| {
            let v = html_unescape(&c[1]);
            v.strip_prefix('\n').unwrap_or(&v).to_string()
        })
    };
    rec.extra_test.input = grab(&RE_F_INPUT);
    rec.extra_test.output = grab(&RE_F_OUTPUT);
    rec.extra_test.result = grab(&RE_F_RESULT);
    if let Some(ref inp) = rec.extra_test.input {
        rec.extra_test.input_truncated = Some(inp.trim_end().ends_with("..."));
    }

    if let Some(am) = RE_ANS_PANEL.captures(html).or_else(|| RE_ANY_CODE.captures(html)) {
        let raw_lang = &am[1];
        let lang = raw_lang.rsplit('-').next().unwrap_or(raw_lang).to_string();
        rec.submission.code_lang = Some(lang);
        rec.submission.source = Some(html_unescape(&am[2]));
    }

    rec
}

pub fn parse_time_limit_ms(tl: Option<&str>) -> u64 {
    let Some(s) = tl else { return 2000 };
    static RE_NUM: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"([0-9]+(?:\.[0-9]+)?)").unwrap());
    let lower = s.to_lowercase();
    let val = RE_NUM
        .captures(&lower)
        .and_then(|c| c[1].parse::<f64>().ok())
        .unwrap_or(2.0);
    if lower.contains("ms") {
        val.round().max(100.0) as u64
    } else {
        (val * 1000.0).round().max(100.0) as u64
    }
}

pub fn parse_memory_limit_kb(ml: Option<&str>) -> u64 {
    let Some(s) = ml else { return 512 * 1024 };
    static RE_NUM: LazyLock<Regex> = LazyLock::new(|| Regex::new(r"([0-9]+(?:\.[0-9]+)?)").unwrap());
    let lower = s.to_lowercase();
    let val = RE_NUM
        .captures(&lower)
        .and_then(|c| c[1].parse::<f64>().ok())
        .unwrap_or(512.0);
    if lower.contains("gb") || lower.contains("gib") {
        (val * 1024.0 * 1024.0).round() as u64
    } else if lower.contains("kb") || lower.contains("kib") {
        val.round() as u64
    } else {
        (val * 1024.0).round() as u64
    }
}
