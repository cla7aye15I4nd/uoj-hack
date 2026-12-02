#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, r;
    DSU(int n) : p(n), r(n, 0) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) r[a]++;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<array<long long, 3>> cons(n);
        vector<long long> vals;
        vals.reserve(2 * n);
        for (int k = 0; k < n; k++) {
            long long i, j, e;
            cin >> i >> j >> e;
            cons[k] = {i, j, e};
            vals.push_back(i);
            vals.push_back(j);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        auto id = [&](long long v) {
            return (int)(lower_bound(vals.begin(), vals.end(), v) - vals.begin());
        };
        int m = vals.size();
        DSU dsu(m);
        // 先合并所有相等约束
        for (auto &c : cons) {
            if (c[2] == 1) dsu.unite(id(c[0]), id(c[1]));
        }
        // 再检查不等约束是否矛盾
        bool ok = true;
        for (auto &c : cons) {
            if (c[2] == 0) {
                if (dsu.find(id(c[0])) == dsu.find(id(c[1]))) {
                    ok = false;
                    break;
                }
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}
