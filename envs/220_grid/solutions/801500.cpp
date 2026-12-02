#include <bits/stdc++.h>
#define FL(i, a, b) for (int i = (a); i <= (b); ++i)
#define FR(i, a, b) for (int i = (a); i >= (b); --i)
#define x first
#define y second
using namespace std;
typedef pair<int, int> p;
typedef long long ll;
constexpr int N = 4e6 + 10;
constexpr int dx[12] = {0, 0, 1, -1, 1, 1, -1, -1, 0, 0, 1, 1};
constexpr int dy[12] = {1, -1, 0, 0, 1, -1, 1, -1, 0, 1, 0, 1};
int n, m, c, v, qr, cnt, f[N], sz[N], ot[N];
p a[N], q[9];
map<p, int>mp, mp2, mp3;
p add(p h, int id) {
    return {h.x + dx[id], h.y + dy[id]};
}
int find(int x) {
    return f[x] == x ? x : find(f[x]);
}
int check(p x) {
    return x.x > 0 && x.x <= n && x.y > 0 && x.y <= m;
}
void insert(p x) {
    --v;
    qr = 0;
    mp[x] = 1;
    FL(i, 0, 3) {
        if (check(add(x, i)) && !mp[add(x, i)]) {
            ++v;
        }
    }
    int u = 0;
    FL(i, 8, 11) {
        p y = add(x, i);
        int w = mp2[y];
        if (!w) {
            mp2[y] = w = ++cnt;
            f[cnt] = cnt, sz[cnt] = 1;
            ot[cnt] = (y.x == 1 || y.x == n + 1 || y.y == 1 || y.y == m + 1);
        }
        w = find(w);
        if (u == w) {
            continue;
        }
        v -= (!ot[w]);
        if (!u) {
            u = w;
            continue;
        }
        if (sz[w] > sz[u]) {
            swap(w, u);
        }
        f[w] = u;
        sz[u] += sz[w];
        ot[u] += ot[w];
        q[++qr] = {w, u};
    }
    v += (!ot[u]);
}
void Solve() {
    scanf("%d %d %d", &n, &m, &c);
    v = 1;
    cnt = 0;
    mp.clear();
    mp2.clear();
    mp3.clear();
    FL(i, 1, c) {
        scanf("%d%d", &a[i].x, &a[i].y);
        insert(a[i]);
    }
    if (v > 1) {
        puts("0");
        return;
    }
    if ((ll)n * m - c <= 2 && (n * m - c < 2 || v == 1)) {
        puts("-1");
        return;
    }
    if (n == 1 || m == 1) {
        puts("1");
        return;
    }
    FL(i, 1, c) {
        FL(j, 0, 7) {
            p y = add(a[i], j);
            if ((!check(y)) || mp[y]) {
                continue;
            }
            if (!mp3[y] && y.x != 1 && y.x != n && y.y != 1 && y.y != m) {
                mp3[y] = 1;
                continue;
            }
            insert(y);
            if (v > 1) {
                puts("1");
                return;
            }
            mp.erase(y);
            while (qr) {
                p w = q[qr--];
                sz[w.y] -= sz[w.x];
                f[w.x] = w.x;
                ot[w.y] -= ot[w.x];
            }
        }
    }
    puts("2");
}
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        Solve();
    }
    return 0;
}
