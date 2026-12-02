#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

const int MAXN = 100005;

struct Edge {
    int to;
    int weight;
};

vector<Edge> adj[MAXN];
int n, m;
bool is_black[MAXN];
vector<int> black_nodes;

// LCA 相关变量
int parent[MAXN][20];
int depth[MAXN];
long long depth_w[MAXN]; // 带权深度，用于快速求距离
int tin[MAXN], tout[MAXN], timer;

// 差分数组
int diff[MAXN];

// DFS预处理LCA和深度
void dfs_lca(int u, int p, int d, long long dw) {
    depth[u] = d;
    depth_w[u] = dw;
    parent[u][0] = p;
    tin[u] = ++timer;
    
    for (int i = 1; i < 20; ++i) {
        parent[u][i] = parent[parent[u][i - 1]][i - 1];
    }
    
    for (auto& e : adj[u]) {
        if (e.to != p) {
            dfs_lca(e.to, u, d + 1, dw + e.weight);
        }
    }
    tout[u] = timer;
}

bool is_ancestor(int u, int v) {
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int get_lca(int u, int v) {
    if (is_ancestor(u, v)) return u;
    if (is_ancestor(v, u)) return v;
    for (int i = 19; i >= 0; --i) {
        if (!is_ancestor(parent[u][i], v)) {
            u = parent[u][i];
        }
    }
    return parent[u][0];
}

// 获取 u->v 和 u->w 路径交集的终点（起点为u）
// 实际上就是求 u, v, w 三个点的“中位数”节点
int get_intersection_end(int u, int v, int w) {
    int l1 = get_lca(u, v);
    int l2 = get_lca(u, w);
    int l3 = get_lca(v, w);
    // 三个LCA中深度最大的那个即为交汇点
    if (depth[l1] >= depth[l2] && depth[l1] >= depth[l3]) return l1;
    if (depth[l2] >= depth[l1] && depth[l2] >= depth[l3]) return l2;
    return l3;
}

// O(1) 获取两点距离
long long get_dist(int u, int v) {
    int l = get_lca(u, v);
    return depth_w[u] + depth_w[v] - 2 * depth_w[l];
}

// 在 candidates 集合中找到离 s 最远的点
// 如果 candidates 为空，则在所有黑点中找
int find_furthest(int s, const vector<int>& candidates) {
    int best_node = -1;
    long long max_d = -1;
    
    const vector<int>& search_space = candidates.empty() ? black_nodes : candidates;
    
    for (int u : search_space) {
        long long d = get_dist(s, u);
        if (d > max_d) {
            max_d = d;
            best_node = u;
        }
    }
    return best_node;
}

// 树上差分：给路径 u->v 上的点计数 +1
void add_path(int u, int v) {
    int l = get_lca(u, v);
    diff[u]++;
    diff[v]++;
    diff[l]--;
    if (parent[l][0] != 0) 
        diff[parent[l][0]]--;
}

// DFS 统计差分结果
int ans_val[MAXN];
void dfs_sum(int u, int p) {
    ans_val[u] = diff[u];
    for (auto& e : adj[u]) {
        if (e.to != p) {
            dfs_sum(e.to, u);
            ans_val[u] += ans_val[e.to];
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> n >> m)) return 0;

    for (int i = 0; i < m; ++i) {
        int u;
        cin >> u;
        is_black[u] = true;
        black_nodes.push_back(u);
    }

    for (int i = 0; i < n - 1; ++i) {
        int u, v, l;
        cin >> u >> v >> l;
        adj[u].push_back({v, l});
        adj[v].push_back({u, l});
    }

    // 预处理 LCA 和距离
    dfs_lca(1, 1, 0, 0); 
    parent[1][0] = 0; // 修正根节点的父节点，方便差分计算

    // 1. 找到黑点的全局直径 (P, Q)
    int arbitrary = black_nodes[0];
    int P = find_furthest(arbitrary, {});
    int Q = find_furthest(P, {});
    long long D = get_dist(P, Q);

    // 2. 识别集合 E_P 和 E_Q
    // E_P: 离 Q 距离为 D 的黑点集合
    // E_Q: 离 P 距离为 D 的黑点集合
    vector<int> E_P, E_Q;
    for (int u : black_nodes) {
        long long dQ = get_dist(u, Q);
        if (dQ == D) E_P.push_back(u);
        
        long long dP = get_dist(u, P);
        if (dP == D) E_Q.push_back(u);
    }

    // 3. 找到 E_P 和 E_Q 内部的直径端点作为关键目标点
    int p1 = -1, p2 = -1;
    if (!E_P.empty()) {
        p1 = find_furthest(E_P[0], E_P);
        p2 = find_furthest(p1, E_P);
    }
    int q1 = -1, q2 = -1;
    if (!E_Q.empty()) {
        q1 = find_furthest(E_Q[0], E_Q);
        q2 = find_furthest(q1, E_Q);
    }

    vector<int> targets;
    if (p1 != -1) targets.push_back(p1);
    if (p2 != -1) targets.push_back(p2);
    if (q1 != -1) targets.push_back(q1);
    if (q2 != -1) targets.push_back(q2);

    // 去重
    sort(targets.begin(), targets.end());
    targets.erase(unique(targets.begin(), targets.end()), targets.end());

    // 4. 处理每个黑点
    for (int u : black_nodes) {
        long long max_d = -1;
        vector<int> my_friends;
        
        // 从关键点中找到离 u 最远的那些
        for (int t : targets) {
            long long d = get_dist(u, t);
            if (d > max_d) {
                max_d = d;
                my_friends.clear();
                my_friends.push_back(t);
            } else if (d == max_d) {
                my_friends.push_back(t);
            }
        }

        // 计算路径交集
        // 交集一定是从 u 开始的一条路径 u -> curr_end
        int curr_end = my_friends[0];
        for (size_t i = 1; i < my_friends.size(); ++i) {
            curr_end = get_intersection_end(u, curr_end, my_friends[i]);
        }

        // 在差分数组中标记路径
        add_path(u, curr_end);
    }

    // 5. 汇总统计
    dfs_sum(1, 0);

    // 6. 找出最佳白点
    int max_unhappy = 0;
    int count_ways = 0;

    for (int i = 1; i <= n; ++i) {
        if (!is_black[i]) { // 只能摧毁白点
            if (ans_val[i] > max_unhappy) {
                max_unhappy = ans_val[i];
                count_ways = 1;
            } else if (ans_val[i] == max_unhappy) {
                count_ways++;
            }
        }
    }

    cout << max_unhappy << " " << count_ways << endl;

    return 0;
}
