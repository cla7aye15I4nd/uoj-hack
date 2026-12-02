// UOJ #79 — 一般图最大匹配 — Emulated UOJ testlib validator
#include "testlib.h"
#include <algorithm>
#include <set>
#include <utility>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 500, "n");
    inf.readSpace();
    int max_m = std::min(124750, n * (n - 1) / 2);
    int m = inf.readInt(1, max_m, "m");
    inf.readEoln();

    std::set<std::pair<int, int>> edges;
    for (int i = 0; i < m; i++) {
        int v = inf.readInt(1, n, "v");
        inf.readSpace();
        int u = inf.readInt(1, n, "u");
        inf.readEoln();
        ensuref(v != u, "Self-loop (%d, %d) on edge %d", v, u, i + 1);
        int a = std::min(v, u), b = std::max(v, u);
        ensuref(edges.insert({a, b}).second, "Duplicate edge (%d, %d) on edge %d", v, u, i + 1);
    }
    inf.readEof();
    return 0;
}
