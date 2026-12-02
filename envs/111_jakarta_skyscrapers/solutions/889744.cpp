#include <bits/extc++.h>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using ui = unsigned int;
using lll = __int128_t;
using ldb = long double;

namespace IO {
const int SIZE = (1 << 21) + 1;
char ibuf[SIZE], *iS, *iT, obuf[SIZE], *oS = obuf, *oT = oS + SIZE - 1;
int _fix = 6;
char _sep = ' ', _end = '\n';
#ifdef ONLINE_JUDGE
#define gc()                                                                   \
    (iS == iT ? (iT = (iS = ibuf) + fread(ibuf, 1, SIZE, stdin),               \
                    (iS == iT ? EOF : *iS++))                                  \
              : *iS++)
#else
#define gc() std::getchar()
#endif
inline void flush() {
    fwrite(obuf, 1, oS - obuf, stdout);
    oS = obuf;
}
inline void putc(char x) {
    *oS++ = x;
    if (oS == oT) flush();
}
inline char getc() { return gc(); }
template <typename T> inline void fr(T& num) {
    num = 0;
    short sign = 1;
    int ch = gc();
    while (ch < '0' || ch > '9') {
        if (ch == EOF || ch == 0) return;
        if (ch == '-') sign = -1;
        ch = gc();
    }
    while (ch >= '0' && ch <= '9') { num = num * 10 + (ch - '0'), ch = gc(); }
    num *= sign;
}
template <> inline void fr(char& ch) {
    ch = gc();
    while (ch <= ' ' && ch != EOF) ch = gc();
}
template <> inline void fr(string& s) {
    s.clear();
    char ch = gc();
    while (ch <= ' ' && ch != EOF) ch = gc();
    while (ch > ' ' && ch != EOF) { s.push_back(ch), ch = gc(); }
}
inline void frl(string& s) {
    s.clear();
    char ch = gc();
    while (ch != EOF && ch != '\n') { s.push_back(ch), ch = gc(); }
}
template <typename T, typename... Args> inline void fr(T& num, Args&... args) {
    fr(num), fr(args...);
}
template <> inline void fr(long double& x) {
    x = 0;
    short s = 1;
    int ch = gc();
    while (ch <= ' ' && ch) ch = gc();
    if (ch == EOF || ch == 0) return;
    if (ch == '-') s = -1, ch = gc();
    while (ch >= '0' && ch <= '9') x = x * 10 + (ch - '0'), ch = gc();
    if (ch == '.') {
        ch = gc();
        long double f = 0, d = 1;
        while (ch >= '0' && ch <= '9')
            f = f * 10 + (ch - '0'), d *= 10, ch = gc();
        x += f / d;
    }
    x *= s;
}
template <> inline void fr(float& x) {
    long double t;
    fr(t);
    x = (float)t;
}
template <> inline void fr(double& x) {
    long double t;
    fr(t);
    x = (double)t;
}
template <typename T, typename U> inline void fr(pair<T, U>& p) {
    fr(p.first, p.second);
}
template <typename T> inline void fr(vector<T>& v) {
    if (v.empty()) {
        int n;
        fr(n), v.resize(n);
    }
    for (auto& x : v) fr(x);
}
template <typename... Ts> inline void fr(tuple<Ts...>& t) {
    apply([](auto&... args) { (fr(args), ...); }, t);
}
template <typename T, size_t N> inline void fr(array<T, N>& a) {
    for (auto& x : a) fr(x);
}
template <typename T> inline void frn(T* nums, int n) {
    for (int i = 1; i <= n; i++) fr(nums[i]);
}
template <typename T> inline void frn(vector<T>& nums, int n) {
    for (int i = 1; i <= n; i++) fr(nums[i]);
}
template <typename T> inline void fw(T x) {
    if (x < 0) putc('-'), x = -x;
    if (x > 9) fw(x / 10);
    putc(x % 10 + '0');
}
template <> inline void fw(long double x) {
    char b[64];
    int n = snprintf(b, sizeof(b), "%.*Lf", _fix, x);
    for (int i = 0; i < n; i++) putc(b[i]);
}
template <> inline void fw(double x) { fw((long double)x); }
template <> inline void fw(float x) { fw((long double)x); }
template <> inline void fw(char ch) { putc(ch); }
template <> inline void fw(string ch) {
    for (auto c : ch) putc(c);
}
template <typename T, typename U> inline void fw(pair<T, U> p) {
    fw(p.first), fw(_sep), fw(p.second);
}
template <typename T> inline void fw(vector<T> v) {
    for (size_t i = 0; i < v.size(); i++) fw(v[i]), fw(_sep);
}
template <typename... Ts> inline void fw(tuple<Ts...> t) {
    apply([](auto&... args) { (fw(args, _sep), ...); }, t);
}
template <typename T, size_t N> inline void fw(array<T, N> a) {
    for (auto x : a) fw(x), fw(_sep);
}
template <typename T> inline void fw(T* nums, int n) {
    for (int i = 1; i <= n; i++) fw(nums[i]), fw(_sep);
}
template <> inline void fw(const char* s) {
    while (*s) putc(*s++);
}
template <typename T> inline void fwn(T num) { fw(num), fw(_end); }
template <typename T, typename... Args> inline void fwn(T num, Args... args) {
    fw(num), fw(_sep), fwn(args...);
}
template <typename T, typename... Args> inline void fw(T num, Args... args) {
    fw(num), fw(_sep), fw(args...);
}
struct Flusher_ {
    ~Flusher_() { flush(); }
} io_flusher_;
} // namespace IO

using IO::fr, IO::frl, IO::frn, IO::fw, IO::fwn;

namespace SOL {
void init() { }
const int N = 3e4 + 5;
void solve() {
    int n, m, s, t;
    fr(n, m);
    vector<vector<int>> d(n);
    vector<bitset<N>> vis(n + 1);
    for (int i = 0, b, p; i < m; ++i) {
        fr(b, p), d[b].emplace_back(p);
        if (!i) s = b;
        if (i == 1) t = b;
    }
    if (s == t) return fwn(0);
    queue<tuple<int, int, int>> q;
    for (int u : d[s]) q.emplace(s, u, 0);
    auto insert = [&](int b, int p, int x) -> void {
        if (!vis[n][b]) {
            vis[n][b] = 1;
            for (int p : d[b])
                if (!vis[b][p]) vis[b][p] = 1, q.emplace(b, p, x);
        }
        if (!vis[b][p]) vis[b][p] = 1, q.emplace(b, p, x);
    };
    while (q.size()) {
        auto [b, p, x] = q.front();
        q.pop();
        if (abs(b - t) == p) return fwn(x + 1);
        if (b + p < n) insert(b + p, p, x + 1);
        if (b - p >= 0) insert(b - p, p, x + 1);
    }
    fwn(-1);
}
}

_Atomic_word main(int argc, char* argv[]) {
    if (argc > 1)
        freopen("in.txt", "r", stdin), freopen("out.txt", "w", stdout);

    int t = 1;
    // fr(t), SOL::init();
    while (t--) SOL::solve();

    return EXIT_SUCCESS;
}
/*
  _ _       _
 | | |___ _| |_____ _ _ _ _ _  _
 | | / / '_| / / -_) '_| '_| || |
 |_|_\_\_| |_\_\___|_| |_|  \_, |
                            |__/
*/

