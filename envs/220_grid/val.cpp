// UOJ #220 — 【NOI2016】网格 — Emulated UOJ testlib validator
#include "testlib.h"
#include <algorithm>
#include <utility>
#include <vector>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int T = inf.readInt(1, 20, "T");
    inf.readEoln();

    long long sum_c = 0;
    for (int tc = 1; tc <= T; ++tc) {
        int n = inf.readInt(1, 1000000000, "n");
        inf.readSpace();
        int m = inf.readInt(1, 1000000000, "m");
        inf.readSpace();
        int c = inf.readInt(0, 100000, "c");
        inf.readEoln();

        long long nm = 1LL * n * m;
        ensuref(1LL * c <= nm, "Testcase %d: c (%d) exceeds n*m (%lld)", tc, c, nm);

        sum_c += c;
        ensuref(sum_c <= 100000, "Total sum of c (%lld) exceeds 100000", sum_c);

        std::vector<std::pair<int, int>> pts;
        pts.reserve(c);
        for (int i = 0; i < c; ++i) {
            int x = inf.readInt(1, n, "x");
            inf.readSpace();
            int y = inf.readInt(1, m, "y");
            inf.readEoln();
            pts.emplace_back(x, y);
        }

        std::sort(pts.begin(), pts.end());
        for (int i = 1; i < c; ++i) {
            ensuref(pts[i] != pts[i - 1],
                    "Testcase %d: duplicate obstacle at (%d, %d)",
                    tc, pts[i].first, pts[i].second);
        }
    }

    inf.readEof();
    return 0;
}
