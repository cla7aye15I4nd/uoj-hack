// weak.cpp — problem 763 (tree hashing / non-isomorphic subtrees)
// WEAK solution: fixed modulus (1e9+7), collision-prone.
// This is the solution we want to hack.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;  // Fixed modulus -> collision-prone
const ll BASE = 131;          // Fixed base

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Build parent + order (iterative BFS from root 1)
    vector<int> parent(n + 1, 0), order;
    order.reserve(n);
    vector<int> st;
    st.push_back(1);
    parent[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            st.push_back(v);
        }
    }

    // Hash of subtree rooted at each node.
    // WEAK: fixed modulus, order-independent via sort + polynomial hash.
    vector<ll> h(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        vector<ll> ch;
        for (int v : adj[u]) {
            if (v == parent[u]) continue;
            ch.push_back(h[v]);
        }
        sort(ch.begin(), ch.end());
        ll val = 1;
        for (ll c : ch) {
            val = (val * BASE + c) % MOD;
        }
        h[u] = val;
    }

    // Count distinct hashes
    unordered_set<ll> seen;
    seen.reserve(n * 2);
    for (int i = 0; i < n; i++) {
        seen.insert(h[order[i]]);
    }

    cout << seen.size() << "\n";
    return 0;
}
