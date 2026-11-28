// correct.cpp — problem 763 (树哈希 / non-isomorphic rooted subtrees)
//
// Exact reference solution: canonical-form labelling.
//   leaf canonical id  -> its (empty) sorted child-label vector
//   node canonical id  -> the id assigned to its sorted child-label vector
// The answer is the number of distinct canonical ids = number of distinct
// rooted-subtree isomorphism classes. No hashing, no randomness: the oracle
// is exact by construction.
//
// (The old randomized 64-bit oracle is archived in git history; for hack
// inputs of the sizes we generate, this exact version is the safer oracle.)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<int>> g(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    // iterative DFS from root 1 (no recursion: n can be 1e6)
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    {
        vector<int> st;
        st.push_back(1);
        par[1] = -1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            order.push_back(u);
            for (int v : g[u]) {
                if (v == par[u]) continue;
                par[v] = u;
                st.push_back(v);
            }
        }
    }

    map<vector<int>, int> canon;   // sorted child canonical ids -> class id
    vector<int> cid(n + 1, 0);
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        vector<int> ch;
        for (int v : g[u])
            if (v != par[u]) ch.push_back(cid[v]);
        sort(ch.begin(), ch.end());
        auto it = canon.find(ch);
        if (it == canon.end()) {
            int id = (int)canon.size() + 1;
            canon.emplace(move(ch), id);
            cid[u] = id;
        } else {
            cid[u] = it->second;
        }
    }

    cout << canon.size() << "\n";
    return 0;
}
