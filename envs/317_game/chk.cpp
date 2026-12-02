// UOJ #317 — 【NOI2017】游戏 — Emulated UOJ testlib Special Judge (SPJ)
#include "testlib.h"
#include <algorithm>
#include <string>
#include <vector>

struct Rule {
    int i;
    char hi;
    int j;
    char hj;
};

static int n, d, m;
static std::string s;
static std::vector<Rule> rules;

static std::string read_and_verify(InStream &st, const char *who, TResult err) {
    if (st.seekEof()) {
        quitf(err, "%s: empty output", who);
    }
    std::string out = st.readToken();
    if (!st.seekEof()) {
        quitf(err, "%s: unexpected trailing tokens in output", who);
    }
    if (out == "-1") {
        return out;
    }
    if ((int)out.size() != n) {
        quitf(err, "%s: expected string of length %d or -1, got length %d", who, n, (int)out.size());
    }
    for (int idx = 0; idx < n; idx++) {
        char c = out[idx];
        if (c != 'A' && c != 'B' && c != 'C') {
            quitf(err, "%s: invalid car '%c' at position %d", who, c, idx + 1);
        }
        if (s[idx] != 'x' && (c - 'A') == (s[idx] - 'a')) {
            quitf(err, "%s: forbidden car '%c' on map '%c' at position %d", who, c, s[idx], idx + 1);
        }
    }
    for (int k = 0; k < m; k++) {
        const Rule &r = rules[k];
        if (out[r.i - 1] == r.hi && out[r.j - 1] != r.hj) {
            quitf(err, "%s: rule %d violated (%d %c -> %d %c, got %c -> %c)",
                  who, k + 1, r.i, r.hi, r.j, r.hj, out[r.i - 1], out[r.j - 1]);
        }
    }
    return out;
}

int main(int argc, char **argv) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt(1, 50000, "n");
    d = inf.readInt(0, std::min(8, n), "d");
    s = inf.readToken();
    m = inf.readInt(1, 100000, "m");
    rules.resize(m);
    for (int k = 0; k < m; k++) {
        rules[k].i = inf.readInt(1, n, "i");
        std::string hi = inf.readToken();
        rules[k].j = inf.readInt(1, n, "j");
        std::string hj = inf.readToken();
        rules[k].hi = hi[0];
        rules[k].hj = hj[0];
    }

    std::string out_ouf = read_and_verify(ouf, "participant", _wa);
    std::string out_ans = read_and_verify(ans, "reference", _fail);

    if (out_ouf == "-1" && out_ans != "-1") {
        quitf(_wa, "participant output -1, but a valid solution exists");
    }
    if (out_ouf != "-1" && out_ans == "-1") {
        quitf(_fail, "participant found a valid solution, but reference output -1");
    }
    quitf(_ok, "%s", out_ouf == "-1" ? "no solution (-1)" : "valid assignment");
}
