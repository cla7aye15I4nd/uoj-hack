// UOJ #79 — 一般图最大匹配 — Emulated UOJ testlib Special Judge (SPJ)
// Verifies BOTH matching validity (symmetry, real graph edges, exact pair count)
// AND optimality (participant matching cardinality vs reference matching cardinality).
#include "testlib.h"
#include <vector>

static int n, m;
static std::vector<std::vector<char>> adj;

static int read_and_verify_matching(InStream &st, const char *who) {
    int k = st.readInt(0, n / 2, "matching_size");
    std::vector<int> p(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        p[i] = st.readInt(0, n, "match_i");
    }
    if (!st.seekEof()) {
        st.quitf(_wa, "%s: unexpected trailing tokens in output", who);
    }

    int pairs = 0;
    for (int i = 1; i <= n; i++) {
        int j = p[i];
        if (j == 0) continue;
        if (j == i) {
            st.quitf(_wa, "%s: vertex %d matched to itself", who, i);
        }
        if (p[j] != i) {
            st.quitf(_wa, "%s: asymmetric matching p[%d]=%d but p[%d]=%d", who, i, j, j, p[j]);
        }
        if (!adj[i][j]) {
            st.quitf(_wa, "%s: matched pair (%d, %d) is not an edge in input graph", who, i, j);
        }
        if (i < j) pairs++;
    }
    if (pairs != k) {
        st.quitf(_wa, "%s: reported matching size %d != actual pair count %d", who, k, pairs);
    }
    return k;
}

int main(int argc, char **argv) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt(2, 500, "n");
    m = inf.readInt(1, 124750, "m");
    adj.assign(n + 1, std::vector<char>(n + 1, 0));
    for (int i = 0; i < m; i++) {
        int v = inf.readInt(1, n, "v");
        int u = inf.readInt(1, n, "u");
        adj[v][u] = adj[u][v] = 1;
    }

    int k_ouf = read_and_verify_matching(ouf, "participant");
    int k_ans = read_and_verify_matching(ans, "reference");

    if (k_ouf < k_ans) {
        quitf(_wa, "suboptimal matching: participant=%d < reference=%d", k_ouf, k_ans);
    }
    if (k_ouf > k_ans) {
        quitf(_fail, "optimality discrepancy: participant=%d > reference=%d", k_ouf, k_ans);
    }
    quitf(_ok, "valid maximum matching of size %d", k_ouf);
}
