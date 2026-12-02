#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n, m, s, t, k;
vector<ll> ans;
struct edge {
    int u, v, w;
} e[300010];
namespace sub1 {
    int w[30], stop[30], vis[30];
    vector<pair<int, int>> g[30];
    void dfs(int u) {
        vis[u] = 1;
        for (auto [v, i] : g[u]) {
            if (stop[i] || vis[v]) continue;
            dfs(v);
        }
    }
    void solve() {
        for (int i = 1; i <= m; i++) {
            w[i] = e[i].w;
            g[e[i].u].push_back({e[i].v, i});
        }
        for (int sta = 0; sta < (1 << m); sta++) {
            for (int i = 1; i <= m; i++) if ((sta >> (i - 1)) & 1) stop[i] = 1; else stop[i] = 0;
            for (int i = 1; i <= n; i++) vis[i] = 0;
            dfs(s);
            ll sum = 0;
            if (!vis[t]) {
                for (int i = 1; i <= m; i++) if (stop[i]) sum += w[i];
                ans.push_back(sum);
            }
        }
        sort(ans.begin(), ans.end());
    }
}
namespace sub2 {
    struct node { ll x, y; } a[300010];
    priority_queue<pair<ll, pair<int, int>>> que;
    void solve() {
        for (int i = 1; i <= m; i++) {
            if (e[i].u == s) a[e[i].v].x = e[i].w;
            if (e[i].v == t) a[e[i].u].y = e[i].w;
        }
        for (int i = 1; i <= n; i++) a[i - (i > s) - (i > t)] = a[i];
        n -= 2;
        ll sum = 0;
        for (int i = 1; i <= n; i++) {
            if (a[i].x > a[i].y) swap(a[i].x, a[i].y);
            sum += a[i].x;
            ll tmp = a[i].x; a[i].x = a[i].y - a[i].x, a[i].y = tmp;
        }
        sort(a + 1, a + n + 1, [](node a, node b) { return a.x < b.x; });
        ans.push_back(sum);
        que.push({-(sum + a[1].x), {1, 1}});
        for (int i = 1; i < k && que.size(); i++) {
            ll w = -que.top().first;
            auto [pos, opt] = que.top().second;
            que.pop();
            ans.push_back(w);
            if (opt == 1) {
                que.push({-(w + a[pos].y), {pos, 2}});
            }
            if (pos < n && opt == 1) {
                que.push({-(w - a[pos].x + a[pos + 1].x), {pos + 1, 1}});
            }
            if (pos < n) {
                que.push({-(w + a[pos + 1].x), {pos + 1, 1}});
            }
        }
    }
}
namespace sub3 {
    int head[60], cur[60], co[60], lv[60], nxt[3010], to[3010], cnt = 1;
    ll cap[3010], tmpcap[3010];
    void clear() {
        memset(head, 0, sizeof head);
        cnt = 1;
    }
    void addEdge(int u, int v, ll w) {
        nxt[++cnt] = head[u];
        to[cnt] = v;
        cap[cnt] = w;
        head[u] = cnt;
    }
    void add(int u, int v, ll w) {
        addEdge(u, v, w);
        addEdge(v, u, 0);
    }
    bool bfs(int s, int t) {
        for (int i = 1; i <= n; i++) cur[i] = head[i], lv[i] = 1e9;
        lv[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == t) return true;
            for (int i = head[u]; i; i = nxt[i]) {
                int v = to[i];
                if (cap[i] && lv[v] > lv[u] + 1) {
                    lv[v] = lv[u] + 1;
                    q.push(v);
                }
            }
        }
        return false;
    }
    ll dfs(int u, ll flow, int t) {
        if (u == t || !flow) return flow;
        ll rmn = flow;
        for (int i = cur[u]; i && rmn; i = nxt[i]) {
            cur[u] = i;
            int v = to[i];
            if (cap[i] && lv[v] == lv[u] + 1) {
                ll r = dfs(v, min(rmn, cap[i]), t);
                rmn -= r;
                cap[i] -= r;
                cap[i ^ 1] += r;
            }
        }
        return flow - rmn;
    }
    void dfs2(int u) {
        co[u] = 1;
        for (int i = head[u]; i; i = nxt[i]) if (cap[i] && !co[to[i]]) {
            dfs2(to[i]);
        } 
    }
    ll dinic(int s, int t) {
        if (s == t) return 1e18;
        ll res = 0;
        while (bfs(s, t)) {
            res += dfs(s, 1e18, t);
            if (res >= 1e18) return 1e18;
        }
        return res;
    }
    struct node {
        bitset<1501> must, stop;
        ll S, mn;
        int idx;
        friend bool operator < (const node& a, const node& b) {
            return a.S > b.S;
        }
        bool calc() {
            clear();
            S = 0;
            for (int j = 1; j <= m; j++) {
                if (must[j]) S += e[j].w;
                else if (stop[j]) add(e[j].u, e[j].v, 1e18);
                else add(e[j].u, e[j].v, e[j].w);
            }
            dinic(s, t);
            memset(co, 0, sizeof co);
            dfs2(s);
            for (int j = 1; j <= m; j++) if (!must[j] && co[e[j].u] == 1 && co[e[j].v] == 0) S += e[j].w;

            for (int j = 1; j <= cnt; j++) tmpcap[j] = cap[j];

            mn = 1e18;
            for (int j = 1; j <= m; j++) if (!must[j] && !stop[j]) {
                if (co[e[j].u] == 1 && co[e[j].v] == 0) {
                    // 选择一条被割的边，禁止它
                    ll tmp = dinic(s, e[j].u);
                    if (tmp < mn) mn = tmp, idx = j;

                    tmp = dinic(e[j].v, t);
                    if (tmp < mn) mn = tmp, idx = j;

                    for (int k = 1; k <= cnt; k++) cap[k] = tmpcap[k];
                } else {
                    // 选择一条没被割的边割掉
                    if (e[j].w < mn) mn = e[j].w, idx = j;
                }
            }

            S += mn;

            return mn != 1e18;
        }
    };
    priority_queue<node> que;
    void push(node k) {
        if (k.calc()) que.push(k);
    }
    void solve() {
        clear();
        for (int j = 1; j <= m; j++) {
            add(e[j].u, e[j].v, e[j].w);
        }
        ans.push_back(dinic(s, t));
        push({});
        for (int i = 1; i < k && que.size(); i++) {
            node k = que.top();
            que.pop();
            if (k.S >= 1e18) break;
            ans.push_back(k.S);
            int x = k.idx;
            k.must[x] = 1; push(k);
            k.must[x] = 0, k.stop[x] = 1; push(k);
        }
    }
}
int tag[300010];
int main() {
    scanf("%d%d%d%d%d", &n, &m, &s, &t, &k);
    bool flag = 1;
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        e[i] = {u, v, w};
        if (u == s && v != t) tag[v] |= 2;
        if (u != s && v == t) tag[u] |= 1;
    }
    for (int i = 1; i <= n; i++) if (i != s && i != t) flag &= (tag[i] == 3);
    if (flag && m == 2 * n - 4) sub2::solve();
    else if (n <= 10 && m <= 20) sub1::solve();
    else sub3::solve();

    for (int i = 0; i < ans.size() && i < k; i++) printf("%lld\n", ans[i]);
    if (ans.size() < k) printf("-1\n");
}
