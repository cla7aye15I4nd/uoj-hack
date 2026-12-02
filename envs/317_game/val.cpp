// UOJ #317 — 【NOI2017】游戏 — Emulated UOJ testlib validator
#include "testlib.h"
#include <algorithm>
#include <string>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 50000, "n");
    inf.readSpace();
    int d = inf.readInt(0, std::min(8, n), "d");
    inf.readEoln();

    std::string s = inf.readToken();
    ensuref((int)s.size() == n, "length of S (%d) != n (%d)", (int)s.size(), n);
    int x_cnt = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        ensuref(c == 'a' || c == 'b' || c == 'c' || c == 'x',
                "invalid map character '%c' at position %d", c, i + 1);
        if (c == 'x') x_cnt++;
    }
    ensuref(x_cnt == d, "number of 'x' in S is %d, expected d=%d", x_cnt, d);
    inf.readEoln();

    int m = inf.readInt(1, 100000, "m");
    inf.readEoln();

    for (int idx = 0; idx < m; idx++) {
        inf.readInt(1, n, "i");
        inf.readSpace();
        std::string hi = inf.readToken();
        ensuref(hi.size() == 1 && (hi[0] == 'A' || hi[0] == 'B' || hi[0] == 'C'),
                "invalid h_i '%s' at rule %d", hi.c_str(), idx + 1);
        inf.readSpace();
        inf.readInt(1, n, "j");
        inf.readSpace();
        std::string hj = inf.readToken();
        ensuref(hj.size() == 1 && (hj[0] == 'A' || hj[0] == 'B' || hj[0] == 'C'),
                "invalid h_j '%s' at rule %d", hj.c_str(), idx + 1);
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
