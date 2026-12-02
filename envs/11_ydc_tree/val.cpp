// UOJ #11 — 【UTR #1】ydc的大树 — Emulated UOJ testlib validator
#include "testlib.h"
#include <numeric>
#include <vector>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(3, 100000, "n");
    inf.readSpace();
    int m = inf.readInt(2, n - 1, "m");
    inf.readEoln();

    std::vector<bool> is_black(n + 1, false);
    for (int i = 0; i < m; i++) {
        if (i > 0) inf.readSpace();
        int b = inf.readInt(1, n, "b_i");
        ensuref(!is_black[b], "duplicate black vertex %d", b);
        is_black[b] = true;
    }
    inf.readEoln();

    std::vector<int> parent(n + 1);
    std::iota(parent.begin(), parent.end(), 0);
    auto find_root = [&](auto &self, int x) -> int {
        return parent[x] == x ? x : parent[x] = self(self, parent[x]);
    };

    int components = n;
    for (int i = 0; i < n - 1; i++) {
        int u = inf.readInt(1, n, "u");
        inf.readSpace();
        int v = inf.readInt(1, n, "v");
        ensuref(u != v, "self-loop on vertex %d", u);
        inf.readSpace();
        inf.readInt(1, 1000, "l");
        inf.readEoln();

        int ru = find_root(find_root, u);
        int rv = find_root(find_root, v);
        ensuref(ru != rv, "cycle detected on edge (%d, %d)", u, v);
        parent[ru] = rv;
        --components;
    }
    ensuref(components == 1, "graph is not connected");
    inf.readEof();
    return 0;
}
