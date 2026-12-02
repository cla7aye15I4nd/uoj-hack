#include <iostream>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

int main() {
    int n{}, m{};
    cin >> n >> m;

    vector<vector<bool>> edges(n + 1, vector<bool>(n + 1));

    for (int i{}; i < m; i++) {
        int u{}, v{};
        cin >> u >> v;
        edges[u][v] = true;
        edges[v][u] = true;
    }

    vector<int> match(n + 1);

    auto bfs = [&](int u) {
        vector<int> label(n + 1, -1);
        vector<int> root(n + 1);
        vector<int> parent(n + 1);
        iota(root.begin(), root.end(), 0);
        queue<int> q{};

        auto augment = [&](int u) {
            while (u != 0) {
                int v{parent[u]};
                int unext{match[v]};
                match[u] = v;
                match[v] = u;
                u = unext;
            }
        };

        auto blossom = [&](int u, int v, int a) {
            while (root[u] != a) {
                parent[u] = v;
                v = match[u];
                if (label[v] == 1) {
                    label[v] = 0;
                    q.push(v);
                }
                root[u] = a;
                root[v] = a;
                u = parent[v];
            }
        };

        vector<int> aux(n * 2 - 1);
        int aux_timer{};
        auto lca = [&](int u, int v) {
            aux_timer++;
            while (true) {
                if (0 != u) {
                    if (aux[u] == aux_timer) {
                        return u;
                    }
                    aux[u] = aux_timer;
                    if (-1 == match[u]) {
                        u = -1;
                    } else {
                        u = root[parent[match[u]]];
                    }
                }
                swap(v, u);
            }
        };

        q.push(u);
        label[u] = 0;
        while (!q.empty()) {
            int u{q.front()}; // new v
            q.pop();
            for (int v{1}; v <= n; v++) {
                if (!edges[u][v]) {
                    continue;
                }
                if (-1 == label[v]) {
                    label[v] = 1;
                    parent[v] = u;
                    if (0 == match[v]) {
                        augment(v);
                        return;
                    }
                    label[match[v]] = 0;
                    q.push(match[v]);
                    continue;
                } else if (0 == label[v] && root[u] != root[v]) {
                    int a = lca(root[u], root[v]);
                    blossom(v, u, a);
                    blossom(u, v, a);
                }
            }
        }
    };

    for (int i{1}; i <= n; i++) {
        if (0 == match[i]) {
            bfs(i);
        }
    }

    int res{};
    for (int i{1}; i <= n; i++) {
        if (match[i] != 0) {
            res++;
        }
    }
    cout << res / 2 << endl;
    for (int i{1}; i <= n; i++) {
        cout << match[i] << ' ';
    }
    cout << endl;
}
