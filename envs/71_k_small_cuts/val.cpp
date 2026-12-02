// UOJ #71 — 【WC2015】k小割 — Emulated UOJ testlib validator
#include "testlib.h"
#include <vector>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(2, 150000, "n");
    inf.readSpace();
    int m = inf.readInt(1, 300000, "m");
    inf.readSpace();
    int s = inf.readInt(1, n, "s");
    inf.readSpace();
    int t = inf.readInt(1, n, "t");
    ensuref(s != t, "s must not equal t");
    inf.readSpace();
    int k = inf.readInt(1, 1000000, "k");
    inf.readEoln();

    int maxw = 0;
    std::vector<int> ex(m), ey(m);
    for (int i = 0; i < m; i++) {
        int x = inf.readInt(1, n, "x_i");
        inf.readSpace();
        int y = inf.readInt(1, n, "y_i");
        ensuref(x != y, "self-loop found");
        inf.readSpace();
        int z = inf.readInt(1, 2147483647, "z_i");
        inf.readEoln();
        ex[i] = x;
        ey[i] = y;
        if (z > maxw) maxw = z;
    }
    inf.readEof();

    bool g1 = (n <= 10 && m <= 20 && k <= 1000000 && maxw <= 65536);
    bool g2 = (n <= 50 && m <= 1500 && k <= 100 && maxw <= 65536);
    bool g3 = false;
    if (n >= 3 && n <= 150000 && m == 2 * n - 4 && k <= 500000) {
        std::vector<bool> from_s(n + 1, false), to_t(n + 1, false);
        bool ok = true;
        for (int i = 0; i < m; i++) {
            int x = ex[i], y = ey[i];
            if (x == s && y != t) {
                if (from_s[y]) { ok = false; break; }
                from_s[y] = true;
            } else if (x != s && y == t) {
                if (to_t[x]) { ok = false; break; }
                to_t[x] = true;
            } else {
                ok = false;
                break;
            }
        }
        if (ok) {
            for (int v = 1; v <= n; v++) {
                if (v != s && v != t && (!from_s[v] || !to_t[v])) {
                    ok = false;
                    break;
                }
            }
        }
        g3 = ok;
    }

    ensuref(g1 || g2 || g3, "input does not match any subtask constraint group");
    return 0;
}
