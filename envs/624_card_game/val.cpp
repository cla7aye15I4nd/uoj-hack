// UOJ #624 — 【统一省选2021 A/B卷】卡牌游戏 — Emulated UOJ testlib validator
#include "testlib.h"
#include <algorithm>
#include <vector>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 1000000, "n");
    inf.readSpace();
    int m = inf.readInt(1, n - 1, "m");
    inf.readEoln();

    std::vector<int> vals;
    vals.reserve(2 * n);

    int prev_a = 0;
    for (int i = 0; i < n; i++) {
        if (i > 0) inf.readSpace();
        int a = inf.readInt(1, 1000000000, "a_i");
        if (i > 0) {
            ensuref(a > prev_a, "a must be strictly increasing (a[%d]=%d <= a[%d]=%d)", i + 1, a, i, prev_a);
        }
        prev_a = a;
        vals.push_back(a);
    }
    inf.readEoln();

    for (int i = 0; i < n; i++) {
        if (i > 0) inf.readSpace();
        int b = inf.readInt(1, 1000000000, "b_i");
        vals.push_back(b);
    }
    inf.readEoln();
    inf.readEof();

    std::sort(vals.begin(), vals.end());
    for (size_t i = 1; i < vals.size(); i++) {
        ensuref(vals[i] != vals[i - 1], "all 2n numbers must be distinct (duplicate %d)", vals[i]);
    }

    (void)m;
    return 0;
}
