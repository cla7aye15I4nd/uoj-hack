#include <bits/stdc++.h>
#pragma GCC optimize("Ofast")
using std::string; using std::tuple;
typedef tuple <int, int, int> tiii;
#define fu(i, a, b) for (auto i = (a); i <= (b); ++i)
#define fd(i, a, b) for (auto i = (a); i >= (b); --i)
#define fr(i, a, b) for (auto i = (a); i < (b); ++i)
#define fo(v, a) for (auto v : a)
#define I inline
const int MAXSZ = 1 << 16, MG = 32;                 // MAXSZ 实测 64K 优于 1M（后者挤占 L2，反而慢 8%~46%）
char buf[MAXSZ + MG], cuf[MAXSZ], *p1 = buf, *p2 = buf;
char DIG[200];
struct InitDIG { InitDIG() { fr (i, 0, 100) DIG[i * 2] = i / 10 + '0', DIG[i * 2 + 1] = i % 10 + '0'; } }_initDIG;
int CCF;
I bool fill() { int r = p2 - p1; memmove(buf, p1, r); p1 = buf; p2 = buf + r + fread(buf + r, 1, MAXSZ, stdin); return *p2 = 0, p2 > p1; }
I bool refil(char *&q) { p1 = q; return fill() ? (q = p1, 1) : 0; }
I void Flush() { fwrite(cuf, 1, CCF, stdout), CCF = 0; }
I void pu(char c) { CCF ^ MAXSZ ? cuf[CCF++] = c : (Flush(), cuf[CCF++] = c); }
template <typename T_T> I bool read(T_T &x) {
    x = 0;
    if (p2 - p1 < MG && !fill()) return 0;
    char *q = p1, c = *q++;
    bool f = 0;
    while (c < '0' || '9' < c) { f = c == '-'; if (q >= p2 && !refil(q)) return 0; c = *q++; }
    while (c >= '0' && c <= '9') x = x * 10 + (c ^ 48), c = *q++;
    p1 = q, f && (x = -x);
    return 1;
}
I bool Check(char c) { return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z'); }
I bool cread(char &x) {
    if (p2 - p1 < MG && !fill()) return 0;
    char *q = p1, c = *q++;
    while (!Check(c)) { if (q >= p2 && !refil(q)) return 0; c = *q++; }
    return x = c, p1 = q, 1;
}
I bool sread(string &s) {
    s = "";
    if (p2 - p1 < MG && !fill()) return 0;
    char *q = p1, c = *q++;
    while (!Check(c)) { if (q >= p2 && !refil(q)) return 0; c = *q++; }
    while (Check(c)) { s += c; if (q >= p2 && !refil(q)) return 0; c = *q++; }
    return p1 = q - 1, 1;
}
I void swrite(const string &s) { for (char c : s) pu(c); }
I void sWrite(const string &s, bool flag = true) { swrite(s), pu(flag ? '\n' : ' '); }
template <typename T_T> I void write(T_T x) {                  // 两位查表：实测比逐位除法快约 19%
    if (CCF + MG >= MAXSZ) Flush();
    char *w = cuf + CCF, tmp[24]; int len = 0;
    unsigned long long v = x;                                      // 无符号 64 位除法优于原生有符号 T_T
    if (x < 0) *w++ = '-', v = 0ull - x;
    while (v >= 100) { unsigned t = v % 100; v /= 100; tmp[len++] = DIG[t * 2 + 1]; tmp[len++] = DIG[t * 2]; }
    if (v >= 10) { tmp[len++] = DIG[v * 2 + 1]; tmp[len++] = DIG[v * 2]; }
    else tmp[len++] = v ^ 48;
    while (len) *w++ = tmp[--len];
    CCF = w - cuf;
}
template <typename T_T> I void Write(T_T x, bool flag = true) { write(x), pu(flag ? '\n' : ' '); }
template <typename T_T> I T_T max(T_T a, T_T b) { return a > b ? a : b; }
template <typename T_T> I T_T min(T_T a, T_T b) { return a < b ? a : b; }
template <typename T_T> I void fmax(T_T &a, T_T b) { a = a > b ? a : b; }
template <typename T_T> I void fmin(T_T &a, T_T b) { a = a < b ? a : b; }

const int N = 3e4 + 5;
int n, m, S, T;
std::queue <tiii> q;
std::bitset <N> vis[N];
std::vector <int> doge[N];

I void insert(int i, int p, int dist) {
    if (vis[i].none()) fo (dg, doge[i]) if (!vis[i].test(dg)) vis[i].set(dg), q.emplace((tiii){i, dg, dist});
    if (!vis[i].test(p)) vis[i].set(p), q.emplace((tiii){i, p, dist});
}
I bool bfs() {
    fo (p, doge[S]) if (!vis[S].test(p)) vis[S].set(p), q.emplace((tiii){S, p, 0});

    while (!q.empty()) {
        int i, p, dist;
        std::tie(i, p, dist) = q.front(); q.pop();

        if (i == T) {
            Write(dist);
            return true;
        }

        if (i + p <= n) insert(i + p, p, dist + 1);
        if (i - p >= 1) insert(i - p, p, dist + 1);
    }
    return false;
}

int main() {
    // auto start = std::chrono::steady_clock::now();

    read(n), read(m);
    fu (i, 1, m) {
        int b, p; read(b), read(p); ++ b;
        if (i == 1) S = b;
        if (i == 2) T = b;
        doge[b].emplace_back(p);
    }

    if (!bfs()) Write(-1);

    // auto end = std::chrono::steady_clock::now();
    // auto Time = std::chrono::duration_cast <std::chrono::microseconds> (end - start).count();
    // printf("Paragram execution time is %.3lf (ms)\n", 1.0 * Time / 1000);
    return Flush(), 0;
}

