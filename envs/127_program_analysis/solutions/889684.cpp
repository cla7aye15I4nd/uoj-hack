#include <bits/stdc++.h>
#define int long long
#define tup tuple<int, int, int>

using namespace std;

struct DSU {
    int n;
    vector<int> par, sz;

    DSU(int n) : n(n) {
        par.resize(n + 7);
        sz.resize(n + 7);
        for (int i = 1; i <= n; i++)
            par[i] = i, sz[i] = 1;
    }

    int fset(int u) {
        return u == par[u] ? u : par[u] = fset(par[u]);
    }

    bool unionset(int u, int v) {
        u = fset(u);
        v = fset(v);
        if (u == v) return false;
        if (sz[u] < sz[v]) swap(u, v);
        par[v] = u;
        sz[u] += sz[v];
        return true;
    }
};

int n, m;
vector<int> vals;
vector<tup> edge; 

void solve() {
    cin >> n;
    edge.clear();
    vals.clear();
    for (int u, v, w, i = 1; i <= n; i++) {
        cin >> u >> v >> w;
        edge.push_back({u, v, w});
        vals.push_back(u);
        vals.push_back(v);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    m = vals.size();
    DSU dsu(m);
    for (auto& [u, v, w] : edge) {
        u = lower_bound(vals.begin(), vals.end(), u) - vals.begin() + 1;
        v = lower_bound(vals.begin(), vals.end(), v) - vals.begin() + 1;
        if (w) dsu.unionset(u, v);
    }
    for (auto [u, v, w] : edge)
        if (!w && dsu.fset(u) == dsu.fset(v)) return cout << "NO" << '\n', void(); 
    cout << "YES" << '\n';
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    int test;
    cin >> test;
    while (test--)
        solve();
    return 0;
}
