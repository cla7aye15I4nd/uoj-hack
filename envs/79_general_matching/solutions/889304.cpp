#include <iostream>
#include <utility>

const int N = 505;
const int M = 250005;

int n, m;
int head[N], to[M], nxt[M], ecnt;
int match[N], fa[N], vis[N], pre[N], dfn[N], tim;
int q[N], ql, qr;

inline void add_edge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

int find(int x) {
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}

int lca(int u, int v) {
    ++tim;
    u = find(u);
    v = find(v);
    while (dfn[u] != tim) {
        dfn[u] = tim;
        u = find(pre[match[u]]);
        if (v) std::swap(u, v);
    }
    return u;
}

void blossom(int u, int v, int l) {
    while (find(u) != l) {
        pre[u] = v;
        v = match[u];
        if (vis[v] == 2) {
            vis[v] = 1;
            q[qr++] = v;
        }
        if (find(u) == u) fa[u] = l;
        if (find(v) == v) fa[v] = l;
        u = pre[v];
    }
}

bool bfs(int s) {
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        vis[i] = 0;
        pre[i] = 0;
    }
    ql = qr = 0;
    vis[s] = 1;
    q[qr++] = s;
    while (ql < qr) {
        int u = q[ql++];
        int fu = find(u);
        for (int i = head[u]; i; i = nxt[i]) {
            int v = to[i];
            if (vis[v] == 2) continue;
            if (!vis[v]) {
                vis[v] = 2;
                pre[v] = u;
                if (!match[v]) {
                    int cur = v;
                    while (cur) {
                        int pv = pre[cur];
                        int nx = match[pv];
                        match[cur] = pv;
                        match[pv] = cur;
                        cur = nx;
                    }
                    return true;
                }
                vis[match[v]] = 1;
                q[qr++] = match[v];
            } else if (fu != find(v)) {
                int l = lca(u, v);
                blossom(u, v, l);
                blossom(v, u, l);
                fu = find(u);
            }
        }
    }
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (!(std::cin >> n >> m)) return 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        add_edge(u, v);
        add_edge(v, u);
    }

    int ans = 0;
    // 贪心初始匹配
    for (int u = 1; u <= n; ++u) {
        if (!match[u]) {
            for (int i = head[u]; i; i = nxt[i]) {
                int v = to[i];
                if (!match[v]) {
                    match[u] = v;
                    match[v] = u;
                    ++ans;
                    break;
                }
            }
        }
    }

    // 带花树增广
    for (int u = 1; u <= n; ++u) {
        if (!match[u] && bfs(u)) {
            ++ans;
        }
    }

    std::cout << ans << '\n';
    for (int i = 1; i <= n; ++i) {
        std::cout << match[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}
