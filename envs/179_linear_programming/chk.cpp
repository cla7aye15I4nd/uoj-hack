// UOJ #179 — 线性规划 — Emulated UOJ testlib Special Judge (SPJ)
// Mirrors the exact checker specification from the UOJ #179 statement:
//   - "Infeasible" / "Unbounded" exact verdict match
//   - Objective F compared with relative/absolute tolerance 1e-6
//   - When t == 1: validates x_j >= -1e-6, F - sum(c_j x_j) == 0, and
//     min(0, b_i - sum(a_ij x_j)) == 0 using positive/non-positive term sums S+ and S-
//     within relative/absolute tolerance 1e-6.
#include "testlib.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

static const long double EPS = 1e-6L;

static bool float_eq(long double a, long double b, long double eps = EPS) {
    if (!std::isfinite(a) || !std::isfinite(b)) return false;
    long double diff = std::fabsl(a - b);
    if (diff <= eps) return true;
    long double scale = std::max(std::fabsl(a), std::fabsl(b));
    return diff <= eps * scale;
}

static long double parse_real(InStream &st, const std::string &tok, const char *who, const char *what) {
    if (tok.empty()) st.quitf(_wa, "%s: empty token for %s", who, what);
    char *endp = nullptr;
    long double val = std::strtold(tok.c_str(), &endp);
    if (endp == tok.c_str() || *endp != '\0' || !std::isfinite(val)) {
        st.quitf(_wa, "%s: invalid real number '%s' for %s", who, tok.c_str(), what);
    }
    return val;
}

enum LpKind { LP_INFEASIBLE, LP_UNBOUNDED, LP_FEASIBLE };

struct LpParsed {
    LpKind kind;
    long double obj;
};

static int n, m, t_flag;
static std::vector<long double> c_vec;
static std::vector<std::vector<long double>> a_mat;
static std::vector<long double> b_vec;

static LpParsed read_and_verify_lp(InStream &st, const char *who) {
    std::string tok = st.readToken();
    if (tok == "Infeasible") {
        if (!st.seekEof()) st.quitf(_wa, "%s: trailing tokens after Infeasible", who);
        return {LP_INFEASIBLE, 0.0L};
    }
    if (tok == "Unbounded") {
        if (!st.seekEof()) st.quitf(_wa, "%s: trailing tokens after Unbounded", who);
        return {LP_UNBOUNDED, 0.0L};
    }

    long double obj = parse_real(st, tok, who, "objective F");
    if (t_flag == 1) {
        std::vector<long double> x(n);
        for (int j = 0; j < n; j++) {
            std::string xt = st.readToken();
            x[j] = parse_real(st, xt, who, "x_j");
            if (x[j] < -EPS) {
                st.quitf(_wa, "%s: variable x[%d]=%.10Lg violates x_j >= 0", who, j + 1, x[j]);
            }
        }
        // 1. Verify F - sum(c_j * x_j) == 0 via S+ vs S-
        long double sp = 0.0L, sm = 0.0L;
        auto add_term = [&](long double term) {
            if (term > 0.0L) sp += term;
            else sm += -term;
        };
        add_term(obj);
        for (int j = 0; j < n; j++) add_term(-c_vec[j] * x[j]);
        if (!float_eq(sp, sm, EPS)) {
            st.quitf(_wa, "%s: objective mismatch F=%.10Lg vs sum(c_j x_j) (S+=%.10Lg, S-=%.10Lg)",
                     who, obj, sp, sm);
        }

        // 2. Verify each constraint b_i - sum(a_ij * x_j) >= 0 via S+ vs S-
        for (int i = 0; i < m; i++) {
            long double lhs_pos = 0.0L, lhs_neg = 0.0L;
            auto add_c = [&](long double term) {
                if (term > 0.0L) lhs_pos += term;
                else lhs_neg += -term;
            };
            add_c(b_vec[i]);
            for (int j = 0; j < n; j++) add_c(-a_mat[i][j] * x[j]);
            // Need b_i - sum(a_ij * x_j) >= 0, i.e., lhs_pos >= lhs_neg (up to tolerance)
            if (lhs_pos < lhs_neg && !float_eq(lhs_pos, lhs_neg, EPS)) {
                st.quitf(_wa, "%s: constraint %d violated (S+=%.10Lg < S-=%.10Lg)",
                         who, i + 1, lhs_pos, lhs_neg);
            }
        }
    }
    if (!st.seekEof()) {
        st.quitf(_wa, "%s: unexpected trailing tokens after solution", who);
    }
    return {LP_FEASIBLE, obj};
}

static const char *kind_str(LpKind k) {
    switch (k) {
        case LP_INFEASIBLE: return "Infeasible";
        case LP_UNBOUNDED:  return "Unbounded";
        case LP_FEASIBLE:   return "Feasible";
    }
    return "?";
}

int main(int argc, char **argv) {
    registerTestlibCmd(argc, argv);

    n = inf.readInt(1, 20, "n");
    m = inf.readInt(1, 20, "m");
    t_flag = inf.readInt(0, 1, "t");
    c_vec.resize(n);
    for (int j = 0; j < n; j++) c_vec[j] = inf.readInt(-100, 100, "c_j");
    a_mat.assign(m, std::vector<long double>(n));
    b_vec.resize(m);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) a_mat[i][j] = inf.readInt(-100, 100, "a_ij");
        b_vec[i] = inf.readInt(-100, 100, "b_i");
    }

    LpParsed r_ouf = read_and_verify_lp(ouf, "participant");
    LpParsed r_ans = read_and_verify_lp(ans, "reference");

    if (r_ouf.kind != r_ans.kind) {
        quitf(_wa, "verdict mismatch: participant=%s vs reference=%s",
              kind_str(r_ouf.kind), kind_str(r_ans.kind));
    }
    if (r_ouf.kind == LP_FEASIBLE && !float_eq(r_ouf.obj, r_ans.obj, EPS)) {
        if (r_ouf.obj < r_ans.obj) {
            quitf(_wa, "suboptimal objective: participant=%.10Lg < reference=%.10Lg",
                  r_ouf.obj, r_ans.obj);
        }
        quitf(_fail, "optimality discrepancy: participant=%.10Lg > reference=%.10Lg",
              r_ouf.obj, r_ans.obj);
    }
    quitf(_ok, "valid LP answer (%s)", kind_str(r_ouf.kind));
}
