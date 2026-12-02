#include <bits/stdc++.h>
#define FOR(i, l, r) for (int i = (l); i <= (r); ++i)
#define ROF(i, r, l) for (int i = (r); i >= (l); --i)
#define popc(x) __builtin_popcount(x)
#define allc(x) (x).begin(), (x).end()
#define SZ(v) (int)v.size()
#define PII pair<int, int>
#define PB push_back
#define MP make_pair
#define FI first
#define SE second
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
bool Mbe;
template <typename A, typename B>
void chkmax(A &a, B b) {
    a = a > b ? a : b;
}
template <typename A, typename B>
void chkmin(A &a, B b) {
    a = a < b ? a : b;
}
namespace lyl {
    const int N = 4e6 + 5;
    const int P = 1145141;
    const int dx[] = {0, 0, 1, -1}; 
    const int dy[] = {1, -1, 0, 0};
    int n, m, c, dfn[N], low[N], timer, ans, col[N], cnt_scc, stk[N], top;
    PII p[N];
    struct Hash_Map {
        int h[P], nxt[N], tot, vl[N];
        PII v[N];
        int get(PII p) {
            return (1ll * (p.FI - 1) * m % P + p.SE - 1) % P;
        }
        void clear() {
            while (tot > 0) {
                h[get(v[tot])] = 0;
                vl[tot] = 0;
                nxt[tot] = 0;
                v[tot] = MP(0, 0);
                --tot;
            }
        }
        void add(PII t, int V) {
            v[++tot] = t;
            vl[tot] = V;
            nxt[tot] = h[get(t)];
            h[get(t)] = tot;
        }
        int Q(PII t) {
            int x = h[get(t)];
            while (x && v[x] != t) {
                x = nxt[x];
            }
            return !x ? 0 : vl[x];
        }
    } id, mp;
    vector<int> G[N], scc[N];
    bool vis[N];
    bool in(int x, int y) {
        return x >= 1 && y >= 1 && x <= n && y <= m;
    }
    void add(int u, int v) {
        if (u == v || u <= 0 || v <= 0) {
            return;
        }
        G[u].PB(v);
        G[v].PB(u);
    }
    int get_id(int x, int y) {
        if (!in(x, y) || !id.Q(MP(x, y))) {
            return -1;
        }
        return id.Q(MP(x, y));
    }
    void dfs(int u) {
        vis[u] = 1;
        for (int v: G[u]) {
            if (vis[v]) {
                continue;
            }
            dfs(v);
        }
    }
    bool cut[N];
    void tarjan(int u, int fa) {
        dfn[u] = low[u] = ++timer;
        int cntson = 0;
        cut[u] = 0;
        for (int v: G[u]) {
            if (v == fa) {
                continue;
            }
            if (!dfn[v]) {
                tarjan(v, u);
                chkmin(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    if (fa) {
                        cut[u] = 1; 
                    } else {
                        ++cntson;
                    }
                } 
                
            } else {
                chkmin(low[u], dfn[v]);
            }
        }
        if (!fa && cntson > 1) {
            cut[u] = 1;
        }
        if (cut[u]) {
            chkmin(ans, 1);
        }
    }
    void Add(int i, int j) {
        int x = get_id(i, j);
        if (x == -1) {
            return;
        }
        FOR (d, 0, 3) {
            int y = get_id(i + dx[d], j + dy[d]);
            if (y == -1) {
                continue;
            }
            add(x, y);
        }
    }
    vector<vector<bool>> hav;
    bool chk() {
        hav.resize(n + 1);
        FOR (i, 1, n) {
            hav[i].resize(m + 1);
            FOR (j, 1, m) {
                hav[i][j] = 0;
            }
        }
        FOR (i, 1, c) {
            hav[p[i].FI][p[i].SE] = 1;
        }
        FOR (i, 1, n) {
            FOR (j, 1, m) {
                if (hav[i][j]) {
                    continue;
                }
                FOR (d, 0, 3) {
                    int x = i + dx[d], y = j + dy[d];
                    if (x >= 1 && y >= 1 && x <= n && y <= m && !hav[x][y]) {
                        return 1;
                    }
                }
                return 0;
            }
        }
    }
    int colcnt, tmpx[N], tmpy[N], kx, ky;
    vector<PII> X[N], Y[N];    
    vector<int> pt[N];
    void bfs(int s) {
        queue<int> q;
        q.push(s);
        col[s] = ++colcnt;
        while (SZ(q)) {
            int u = q.front();
            q.pop();
            for (int v: G[u]) {
                if (col[v]) {
                    continue;
                }
                q.push(v);
                col[v] = colcnt;
            }
        }
    }
    void Chk(int x, int y, int &lst, bool &flag, vector<int> &vec) {
        if (!flag) {
            return;
        }
        FOR (d, 0, 3) {
            int tx = x + dx[d], ty = y + dy[d];
            if (!id.Q(MP(tx, ty))) {
                continue;
            }
            int t = id.Q(MP(tx, ty));
            if (lst != -1 && lst != col[t]) {
                flag = 0;
                return;
            }
            lst = col[t];
            vec.PB(t);
        }
    }
    void bfs2(int s, bool &flag, vector<int> &vec) {
        vec.clear();
        queue<int> q;
        q.push(s);
        vis[s] = 1;
        int lst = -1;
        while (SZ(q)) {
            int x = p[q.front()].FI, y = p[q.front()].SE;
            q.pop();
            Chk(x, y, lst, flag, vec);
            FOR (i, x - 1, x + 1) {
                FOR (j, y - 1, y + 1) {
                    int ID = mp.Q(MP(i, j));
                    if (!vis[ID] && ID) {
                        q.push(ID);
                        vis[ID] = 1;
                    }
                }
            }
        }
    }
    int F[N], dep[N];
    void DFS(int u, int fa) {
        F[u] = fa;
        dep[u] = dep[fa] + 1;
        for (int v: G[u]) {
            if (v == fa) {
                continue;
            }
            DFS(v, u);
        }
    }
    void solve() {
        cin >> n >> m >> c;
        ans = 2;
        FOR (i, 1, c) {
            cin >> p[i].FI >> p[i].SE;
            mp.add(p[i], i);
        }
        if (c >= 1ll * n * m - 1) {
            id.clear();
            mp.clear();
            cout << -1 << '\n';
            return;
        }
        if (c == 1ll * n * m - 2) {
            id.clear();
            mp.clear();
            if (chk()) {
                cout << -1 << '\n';
            } else {
                cout << 0 << '\n';
            }
            return;
        }
        p[c + 1] = MP(2, 2);
        p[c + 2] = MP(n - 1, m - 1);
        p[c + 3] = MP(n - 1, 2);
        p[c + 4] = MP(2, m - 1);
        int tot = 0;
        FOR (i, 1, c + 4) {
            FOR (x, p[i].FI - 1, p[i].FI + 1) {
                FOR (y, p[i].SE - 1, p[i].SE + 1) {
                    if (!in(x, y) || id.Q(MP(x, y)) || mp.Q(MP(x, y))) {
                        continue;
                    }
                    id.add(MP(x, y), ++tot);
                }
            }
        }
        vector<int> tmp;
        FOR (i, 1, c) {
            tmp.PB(p[i].FI);
        }
        sort(allc(tmp));
        FOR (i, 0, c - 1) {
            if (!i || tmp[i] != tmp[i - 1]) {
                if (!id.Q(MP(tmp[i], 1)) && !mp.Q(MP(tmp[i], 1))) {
                    id.add(MP(tmp[i], 1), ++tot);
                }
                if (!id.Q(MP(tmp[i], m)) && !mp.Q(MP(tmp[i], m))) {
                    id.add(MP(tmp[i], m), ++tot);
                }
            }
        }
        tmp.clear();
        FOR (i, 1, c) {
            tmp.PB(p[i].SE);
        }
        sort(allc(tmp));
        FOR (i, 0, c - 1) {
            if (!i || tmp[i] != tmp[i - 1]) {
                if (!id.Q(MP(1, tmp[i])) && !mp.Q(MP(1, tmp[i]))) {
                    id.add(MP(1, tmp[i]), ++tot);
                }
                if (!id.Q(MP(n, tmp[i])) && !mp.Q(MP(n, tmp[i]))) {
                    id.add(MP(n, tmp[i]), ++tot);
                }
            }
        }
        kx = ky = 0;
        vector<pair<PII, int>> pts;
        FOR (i, 1, id.tot) {
            if (id.vl[i]) {
                pts.PB(MP(id.v[i], id.vl[i]));
            }
        }
        FOR (i, 1, mp.tot) {
            pts.PB(MP(mp.v[i], 0));
        }
        for (auto [pp, id]: pts) {
            tmpx[++kx] = pp.FI;
            tmpy[++ky] = pp.SE;
            X[kx].clear();
            Y[ky].clear();
        }
        sort(tmpx + 1, tmpx + kx + 1);
        sort(tmpy + 1, tmpy + ky + 1);
        kx = unique(tmpx + 1, tmpx + kx + 1) - tmpx - 1;
        ky = unique(tmpy + 1, tmpy + ky + 1) - tmpy - 1;
        for (auto [pp, id]: pts) {
            int tx = pp.FI, ty = pp.SE;
            tx = lower_bound(tmpx + 1, tmpx + kx + 1, tx) - tmpx;
            ty = lower_bound(tmpy + 1, tmpy + ky + 1, ty) - tmpy;
            X[tx].PB(MP(ty, id));
            Y[ty].PB(MP(tx, id));
        }
        FOR (i, 1, kx) {
            sort(allc(X[i]));
            FOR (j, 1, SZ(X[i]) - 1) {
                int u = X[i][j - 1].SE, v = X[i][j].SE;
                add(u, v);
            }
        }
        FOR (i, 1, ky) {
            sort(allc(Y[i]));
            FOR (j, 1, SZ(Y[i]) - 1) {
                int u = Y[i][j - 1].SE, v = Y[i][j].SE;
                add(u, v);
            }
        }
        colcnt = 0;
        FOR (i, 1, tot) {
            if (!col[i]) {
                bfs(i);
            }
        }
        bool flag = 1;
        FOR (i, 1, c) {
            vis[i] = 0;
        }
        int tt = 0;
        FOR (i, 1, c) {
            if (!vis[i]) {
                bfs2(i, flag, pt[++tt]);
            }
        }
        FOR (i, 1, c) {
            vis[i] = 0;
        }
        if (!flag) {
            cout << 0 << '\n';
            id.clear();
            mp.clear();
            FOR (i, 1, tot) {
                vis[i] = 0;
                dfn[i] = low[i] = col[i] = 0;
                G[i].clear();
            }
            return;
        }
        if (n == 1 || m == 1) {
            cout << 1 << '\n';
            id.clear();
            mp.clear();
            FOR (i, 1, tot) {
                vis[i] = 0;
                dfn[i] = low[i] = col[i] = 0;
                G[i].clear();
            }
            return;
        }
        timer = top = cnt_scc = 0;
        FOR (i, 1, tot) {
            if (!dfn[i]) {
                tarjan(i, 0);
            }
        }
        // FOR (i, 1, tot + cnt_scc) {
        //     G[i].clear();
        //     dep[i] = 0;
        // }
        // FOR (i, 1, cnt_scc) {
        //     for (int u: scc[i]) {
        //         G[i + tot].PB(u);
        //         G[u].PB(i + tot);
        //     }
        //     scc[i].clear();
        // }
        // FOR (i, 1, tot + cnt_scc) {
        //     if (!dep[i]) {
        //         DFS(i, 0);
        //     }
        // }
        // FOR (i, 1, tt) {
        //     if (SZ(pt[i]) == 1) {
        //         continue;
        //     }
        //     vector<int> vec;
        //     for (int u: pt[i]) {
        //         vec.PB(F[u]);    
        //     }
        //     sort(allc(vec), [](int x, int y){
        //         return dep[x] < dep[y];
        //     });
        //     FOR (j, 2, SZ(vec) - 1) {
        //         if (vec[j] != vec[j - 1]) {
        //             chkmin(ans, 1);
        //         }
        //     }
        //     if (vec[0] == vec[1]) {
        //         continue;
        //     }
        //     int uu = 0;
        //     for (int u: pt[i]) {
        //         if (F[u] == vec[0]) {
        //             uu = u;
        //         }
        //     }
        //     if (F[vec[1]] != uu) {
        //         chkmin(ans, 1);
        //     }
        // }
        id.clear();
        mp.clear();
        FOR (i, 1, tot + cnt_scc) {
            vis[i] = 0;
            dfn[i] = low[i] = col[i] = 0;
            G[i].clear();
        }
        cout << ans << '\n';
    }
}
bool Meb;
int main() {
    // freopen(".in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        lyl::solve();
    }
    // cerr << "Space: " << abs(&Meb - &Mbe) / 1024.0 / 1024.0 << "MB\n";
    // cerr << "Time: " << clock() * 1000.0 / CLOCKS_PER_SEC << "ms\n";
    return 0;
}
