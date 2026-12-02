// better2 + 混合策略：先直接试 mask 0（一次 2-SAT，可满足即输出），失败才走投影算法。
// better.cpp 的常数优化版：算法相同（先投影掉非 x 变量，再在 6d 个 X 文字上枚举 2^d 个 mask），
// 改动：fread 快读、CSR 邻接表、单个 uint64 位集（d ≤ 8 ⇒ 6d ≤ 48）、SCC 弹出时顺带求可达集。
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
using namespace std;
typedef uint64_t u64;

static char ibuf[1 << 25]; int ip = 0, ilen = 0;
inline int readInt() { while (ibuf[ip] < '0' || ibuf[ip] > '9') ip++; int x = 0; while (ibuf[ip] >= '0' && ibuf[ip] <= '9') x = x * 10 + ibuf[ip++] - '0'; return x; }
inline char readCh() { while (ibuf[ip] <= ' ') ip++; return ibuf[ip++]; }

int n, d, m, L, N;
int posBase[50005], xid[50005], Fb[50005];
char S[50005];
vector<int> eu, ev;                    // 边表（构建 CSR 前）
vector<int> off, adj;
vector<int> dfn, low, comp, stk, itr, cs; vector<char> ins; int tim, cc;
vector<u64> reach;

inline int lit(int i, int h) {
    if (xid[i] >= 0) return posBase[i] + 2 * h;
    if (h == Fb[i]) return -1;
    return posBase[i] + (h == (Fb[i] == 0 ? 1 : 0) ? 0 : 1);
}
void buildCSR() {
    off.assign(N + 1, 0);
    for (int u : eu) off[u + 1]++;
    for (int i = 0; i < N; i++) off[i + 1] += off[i];
    adj.resize(eu.size());
    vector<int> p(off.begin(), off.end() - 1);
    for (size_t k = 0; k < eu.size(); k++) adj[p[eu[k]]++] = ev[k];
}
// 迭代 Tarjan；withReach 时在 SCC 弹出时求其可达的 X 文字位集（后继 SCC 已先弹出）
void tarjan(bool withReach) {
    dfn.assign(N, 0); low.assign(N, 0); comp.assign(N, -1); ins.assign(N, 0); itr.assign(N, 0);
    stk.clear(); cs.clear(); tim = cc = 0;
    if (withReach) reach.assign(N, 0);
    for (int s = 0; s < N; s++) if (!dfn[s]) {
        cs.push_back(s); dfn[s] = low[s] = ++tim; stk.push_back(s); ins[s] = 1; itr[s] = off[s];
        while (!cs.empty()) {
            int u = cs.back();
            if (itr[u] < off[u + 1]) {
                int v = adj[itr[u]++];
                if (!dfn[v]) { dfn[v] = low[v] = ++tim; stk.push_back(v); ins[v] = 1; itr[v] = off[v]; cs.push_back(v); }
                else if (ins[v] && dfn[v] < low[u]) low[u] = dfn[v];
            } else {
                cs.pop_back();
                if (!cs.empty() && low[u] < low[cs.back()]) low[cs.back()] = low[u];
                if (low[u] == dfn[u]) {
                    size_t top = stk.size();
                    while (true) { int w = stk[--top]; ins[w] = 0; comp[w] = cc; if (w == u) break; }
                    if (withReach) {
                        u64 r = 0;
                        for (size_t t = top; t < stk.size(); t++) {
                            int w = stk[t];
                            if (w < L) r |= 1ULL << w;
                            for (int e = off[w]; e < off[w + 1]; e++) { int c2 = comp[adj[e]]; if (c2 != cc) r |= reach[c2]; }
                        }
                        reach[cc] = r;
                    }
                    stk.resize(top); cc++;
                }
            }
        }
    }
}
int main() {
    ilen = fread(ibuf, 1, sizeof(ibuf) - 1, stdin); ibuf[ilen] = 0;
    n = readInt(); d = readInt();
    while (ibuf[ip] <= ' ') ip++;
    memcpy(S, ibuf + ip, n); ip += n;
    m = readInt();
    vector<int> xs;
    for (int i = 0; i < n; i++) if (S[i] == 'x') { xid[i] = xs.size(); xs.push_back(i); Fb[i] = -1; } else { xid[i] = -1; Fb[i] = S[i] - 'a'; }
    L = 6 * d; int cur = L;
    for (int t = 0; t < d; t++) posBase[xs[t]] = 6 * t;
    for (int i = 0; i < n; i++) if (xid[i] < 0) { posBase[i] = cur; cur += 2; }
    N = cur;
    eu.reserve(2 * m + 5 * d); ev.reserve(2 * m + 5 * d);
    for (int k = 0; k < m; k++) {
        int i = readInt() - 1; char hi = readCh() - 'A'; int j = readInt() - 1; char hj = readCh() - 'A';
        int a = lit(i, hi); if (a < 0) continue;
        int b = lit(j, hj);
        if (b < 0) { eu.push_back(a); ev.push_back(a ^ 1); }
        else { eu.push_back(a); ev.push_back(b); eu.push_back(b ^ 1); ev.push_back(a ^ 1); }
    }
    size_t baseE = eu.size();
    auto addPsi = [&](int msk) {
        for (int t = 0; t < d; t++) {
            int Fh = (msk >> t) & 1, P = Fh ^ 1;
            int f = 6 * t + 2 * Fh, p = 6 * t + 2 * P, q = 6 * t + 4;
            int E[5][2] = {{f, f ^ 1}, {p ^ 1, q}, {q ^ 1, p}, {p, q ^ 1}, {q, p ^ 1}};
            for (auto& e : E) { eu.push_back(e[0]); ev.push_back(e[1]); }
        }
    };
    auto output = [&]() {
        static char out[50010];
        for (int i = 0; i < n; i++) {
            if (xid[i] >= 0) {
                for (int h = 0; h < 3; h++) { int v = posBase[i] + 2 * h; if (comp[v] < comp[v ^ 1]) out[i] = 'A' + h; }
            } else {
                int a = (Fb[i] == 0) ? 1 : 0, b = 3 - Fb[i] - a, v = posBase[i];
                out[i] = 'A' + (comp[v] < comp[v + 1] ? a : b);
            }
        }
        out[n] = '\n';
        fwrite(out, 1, n + 1, stdout);
    };
    // 快速路径：mask 0
    addPsi(0);
    buildCSR();
    tarjan(false);
    {
        bool ok = true;
        for (int v = 0; v < N && ok; v += 2) if (comp[v] == comp[v + 1]) ok = false;
        if (ok) { output(); return 0; }
    }
    eu.resize(baseE); ev.resize(baseE);
    buildCSR();
    tarjan(true);
    for (int v = 0; v < N; v += 2) if (comp[v] == comp[v + 1]) { puts("-1"); return 0; }
    u64 R[48], G[48];
    for (int a = 0; a < L; a++) R[a] = reach[comp[a]];
    int found = -1;
    for (int mask = 0; mask < (1 << d) && found < 0; mask++) {
        memcpy(G, R, sizeof(u64) * L);
        for (int t = 0; t < d; t++) {
            int Fh = (mask >> t) & 1, P = Fh ^ 1;
            int f = 6 * t + 2 * Fh, p = 6 * t + 2 * P, q = 6 * t + 4;
            G[f] |= 1ULL << (f ^ 1);
            G[p ^ 1] |= 1ULL << q; G[q ^ 1] |= 1ULL << p; G[p] |= 1ULL << (q ^ 1); G[q] |= 1ULL << (p ^ 1);
        }
        for (int k = 0; k < L; k++) { u64 bk = 1ULL << k, gk = G[k]; for (int a = 0; a < L; a++) if (G[a] & bk) G[a] |= gk; }
        bool ok = true;
        for (int a = 0; a < L && ok; a += 2) if (((G[a] >> (a ^ 1)) & 1) && ((G[a ^ 1] >> a) & 1)) ok = false;
        if (ok) found = mask;
    }
    if (found < 0) { puts("-1"); return 0; }
    eu.resize(baseE); ev.resize(baseE);
    addPsi(found);
    buildCSR();
    tarjan(false);
    output();
}

