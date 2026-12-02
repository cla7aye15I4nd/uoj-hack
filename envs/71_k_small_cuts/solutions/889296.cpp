#include <algorithm>
#include <bit>
#include <cstdint>
#include <deque>
#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

static constexpr int64_t INF = 4'000'000'000'000'000'000LL; // 4e18
static constexpr int64_t INF_CHECK = 10'000'000'000'000'000LL; // 1e16

// 1. 自由边（与 s->t 无关的边）的懒惰子集和生成器
struct FreeComp {
    vector<int64_t> w;
    vector<int64_t> cuts;
    struct Node {
        int64_t val;
        int idx;
        bool operator>(const Node& o) const { return val > o.val; }
    };
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    bool inited = false;

    void init(vector<int64_t> weights) {
        w = std::move(weights);
        sort(w.begin(), w.end());
        cuts.push_back(0);
    }

    bool get_cut(int rank, int64_t& out) {
        if (!inited && rank >= 1) {
            inited = true;
            if (!w.empty()) pq.push({w[0], 0});
        }
        while ((int)cuts.size() <= rank) {
            if (pq.empty()) return false;
            Node cur = pq.top();
            pq.pop();
            cuts.push_back(cur.val);
            if (cur.idx + 1 < (int)w.size()) {
                pq.push({cur.val + w[cur.idx + 1], cur.idx + 1});
                pq.push({cur.val - w[cur.idx] + w[cur.idx + 1], cur.idx + 1});
            }
        }
        out = cuts[rank];
        return true;
    }
};

// 2. 单点且无重边分量：仅 3 种合法割
struct PairComp {
    int64_t c[3];
    bool get_cut(int rank, int64_t& out) const {
        if (rank >= 3) return false;
        out = c[rank];
        return true;
    }
};

// 3. 单点且有重边分量
struct SingleComp {
    vector<int64_t> a, b;
    int64_t wa = 0, wb = 0;
    vector<int64_t> cuts;
    struct Node {
        int64_t val;
        uint8_t type; // 1: wa根, 2: wb根, 3: wa+b子集, 4: wb+a真子集
        int idx;
        int cnt;
        bool operator>(const Node& o) const { return val > o.val; }
    };
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    bool inited = false;

    void init(vector<int64_t> av, vector<int64_t> bv) {
        a = std::move(av);
        b = std::move(bv);
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        for (int64_t x : a) wa += x;
        for (int64_t x : b) wb += x;
        cuts.push_back(min(wa, wb));
    }

    bool get_cut(int rank, int64_t& out) {
        if (!inited && rank >= 1) {
            inited = true;
            pq.push({wa, 1, 0, 0});
            pq.push({wb, 2, 0, 0});
            // 弹出最小值以和 cuts[0] 对齐
            Node first = pq.top();
            pq.pop();
            expand(first);
        }
        while ((int)cuts.size() <= rank) {
            if (pq.empty()) return false;
            Node cur = pq.top();
            pq.pop();
            cuts.push_back(cur.val);
            expand(cur);
        }
        out = cuts[rank];
        return true;
    }

    void expand(const Node& cur) {
        if (cur.type == 1) {
            if (!b.empty()) pq.push({cur.val + b[0], 3, 0, 1});
        } else if (cur.type == 2) {
            if (a.size() >= 2) pq.push({cur.val + a[0], 4, 0, 1});
        } else if (cur.type == 3) {
            if (cur.idx + 1 < (int)b.size()) {
                pq.push({cur.val + b[cur.idx + 1], 3, cur.idx + 1, cur.cnt + 1});
                pq.push({cur.val - b[cur.idx] + b[cur.idx + 1], 3, cur.idx + 1, cur.cnt});
            }
        } else {
            if (cur.idx + 1 < (int)a.size()) {
                if (cur.cnt + 1 < (int)a.size()) {
                    pq.push({cur.val + a[cur.idx + 1], 4, cur.idx + 1, cur.cnt + 1});
                }
                pq.push({cur.val - a[cur.idx] + a[cur.idx + 1], 4, cur.idx + 1, cur.cnt});
            }
        }
    }
};

// 4. 一般分量：Lawler-Murty + 增量 Dinic + 平行边合并 + 上界剪枝
struct LawlerMurtyComp {
    int N, M_sup, s, t, k_limit;
    int64_t global_limit = -1;

    vector<int> head, to, nxt;
    vector<int> eu, ev;
    vector<vector<int64_t>> weights, prefix_w;
    vector<int64_t> total_w;

    // Dinic 与增量操作缓冲
    vector<int64_t> rcap;
    vector<int> level, cur_arc, bfs_q;
    vector<uint8_t> in_A, in_C;
    vector<uint8_t> sup_state;
    vector<int> o_p_idx, C_sup;
    vector<pair<int, int64_t>> undo_log;

    struct StateNode {
        int parent;
        int sup_edge;
        int p_idx;
        uint8_t type; // 1: 全选入 I, 2: 选第 p_idx 条入 O
    };
    vector<StateNode> nodes;
    vector<vector<int64_t>> r_pools;

    struct PQItem {
        int64_t val;
        bool is_flow;
        int id;
        int idx;
        bool operator>(const PQItem& o) const { return val > o.val; }
    };
    priority_queue<PQItem, vector<PQItem>, greater<PQItem>> pq;
    priority_queue<int64_t> best_k; // 最大堆，维护当前第 k 小上界
    vector<int64_t> cuts;

    void init(int n_verts, int src, int sink, int k_lim,
              vector<tuple<int, int, int64_t>>& edges) {
        N = n_verts;
        s = src;
        t = sink;
        k_limit = k_lim;

        sort(edges.begin(), edges.end());
        for (size_t i = 0; i < edges.size();) {
            int u = get<0>(edges[i]);
            int v = get<1>(edges[i]);
            size_t j = i;
            vector<int64_t> wlist;
            int64_t sum = 0;
            while (j < edges.size() && get<0>(edges[j]) == u && get<1>(edges[j]) == v) {
                int64_t w = get<2>(edges[j]);
                wlist.push_back(w);
                sum += w;
                ++j;
            }
            vector<int64_t> pref(wlist.size() + 1, 0);
            for (size_t p = 0; p < wlist.size(); ++p) pref[p + 1] = pref[p] + wlist[p];
            eu.push_back(u);
            ev.push_back(v);
            weights.push_back(std::move(wlist));
            prefix_w.push_back(std::move(pref));
            total_w.push_back(sum);
            i = j;
        }
        M_sup = (int)eu.size();

        head.assign(N, -1);
        to.resize(2 * M_sup);
        nxt.resize(2 * M_sup);
        rcap.resize(2 * M_sup);
        for (int e = 0; e < M_sup; ++e) {
            int a = 2 * e, b = 2 * e + 1;
            to[a] = ev[e]; nxt[a] = head[eu[e]]; head[eu[e]] = a;
            to[b] = eu[e]; nxt[b] = head[ev[e]]; head[ev[e]] = b;
            rcap[a] = total_w[e];
            rcap[b] = 0;
        }

        level.resize(N);
        cur_arc.resize(N);
        bfs_q.resize(N);
        in_A.resize(N);
        in_C.resize(M_sup);
        sup_state.resize(M_sup);
        o_p_idx.resize(M_sup);

        int64_t F0 = dinic(s, t, INF_CHECK, -1, false);
        nodes.push_back({-1, -1, 0, 0});
        pq.push({F0, true, 0, 0});
        record_push(F0);
    }

    bool can_push(int64_t val) const {
        if (global_limit != -1 && val >= global_limit) return false;
        if ((int)best_k.size() == k_limit && val >= best_k.top()) return false;
        return true;
    }

    void record_push(int64_t val) {
        if ((int)best_k.size() < k_limit) {
            best_k.push(val);
        } else if (val < best_k.top()) {
            best_k.pop();
            best_k.push(val);
        }
    }

    inline bool allowed(int v, int mode) const {
        if (mode == -1) return true;
        return in_A[v] == mode;
    }

    bool bfs(int src, int sink, int mode) {
        fill(level.begin(), level.end(), -1);
        level[src] = 0;
        int qh = 0, qt = 0;
        bfs_q[qt++] = src;
        while (qh < qt) {
            int u = bfs_q[qh++];
            if (u == sink) break;
            for (int arc = head[u]; arc != -1; arc = nxt[arc]) {
                if (rcap[arc] > 0) {
                    int v = to[arc];
                    if (level[v] == -1 && allowed(v, mode)) {
                        level[v] = level[u] + 1;
                        bfs_q[qt++] = v;
                    }
                }
            }
        }
        return level[sink] != -1;
    }

    int64_t dfs(int u, int sink, int64_t pushed, bool rec) {
        if (u == sink || pushed == 0) return pushed;
        int64_t total = 0;
        for (int& arc = cur_arc[u]; arc != -1; arc = nxt[arc]) {
            int v = to[arc];
            if (rcap[arc] > 0 && level[v] == level[u] + 1) {
                int64_t tr = dfs(v, sink, min(pushed - total, rcap[arc]), rec);
                if (tr > 0) {
                    if (rec) {
                        undo_log.push_back({arc, rcap[arc]});
                        undo_log.push_back({arc ^ 1, rcap[arc ^ 1]});
                    }
                    rcap[arc] -= tr;
                    rcap[arc ^ 1] += tr;
                    total += tr;
                    if (total == pushed) return total;
                }
            }
        }
        return total;
    }

    int64_t dinic(int src, int sink, int64_t limit, int mode, bool rec) {
        int64_t flow = 0;
        while (flow < limit && bfs(src, sink, mode)) {
            copy(head.begin(), head.end(), cur_arc.begin());
            while (flow < limit) {
                int64_t pushed = dfs(src, sink, limit - flow, rec);
                if (pushed == 0) break;
                flow += pushed;
            }
        }
        return flow;
    }

    void expand_flow(int node_id) {
        fill(sup_state.begin(), sup_state.end(), 0);
        int64_t fixed_cost = 0;
        int cur = node_id;
        while (cur != -1) {
            const auto& nd = nodes[cur];
            if (nd.sup_edge != -1) {
                int e = nd.sup_edge;
                sup_state[e] = nd.type;
                if (nd.type == 1) {
                    fixed_cost += total_w[e];
                } else {
                    o_p_idx[e] = nd.p_idx;
                    fixed_cost += prefix_w[e][nd.p_idx];
                }
            }
            cur = nd.parent;
        }

        for (int e = 0; e < M_sup; ++e) {
            if (sup_state[e] == 0) rcap[2 * e] = total_w[e];
            else if (sup_state[e] == 1) rcap[2 * e] = 0;
            else rcap[2 * e] = INF;
            rcap[2 * e + 1] = 0;
        }
        int64_t F = dinic(s, t, INF_CHECK, -1, false);
        int64_t cur_val = fixed_cost + F;

        fill(in_A.begin(), in_A.end(), 0);
        in_A[s] = 1;
        int qh = 0, qt = 0;
        bfs_q[qt++] = s;
        while (qh < qt) {
            int u = bfs_q[qh++];
            for (int arc = head[u]; arc != -1; arc = nxt[arc]) {
                if (rcap[arc] > 0 && !in_A[to[arc]]) {
                    in_A[to[arc]] = 1;
                    bfs_q[qt++] = to[arc];
                }
            }
        }

        C_sup.clear();
        fill(in_C.begin(), in_C.end(), 0);
        for (int e = 0; e < M_sup; ++e) {
            if (sup_state[e] == 0 && in_A[eu[e]] && !in_A[ev[e]]) {
                C_sup.push_back(e);
                in_C[e] = 1;
            }
        }

        vector<int64_t> R_w;
        for (int e = 0; e < M_sup; ++e) {
            if (sup_state[e] == 0 && !in_C[e]) {
                R_w.insert(R_w.end(), weights[e].begin(), weights[e].end());
            } else if (sup_state[e] == 2) {
                int p = o_p_idx[e];
                for (int j = p + 1; j < (int)weights[e].size(); ++j) {
                    R_w.push_back(weights[e][j]);
                }
            }
        }
        if (!R_w.empty()) {
            sort(R_w.begin(), R_w.end());
            int64_t cand = cur_val + R_w[0];
            if (can_push(cand)) {
                int r_id = (int)r_pools.size();
                r_pools.push_back(std::move(R_w));
                pq.push({cand, false, r_id, 0});
                record_push(cand);
            }
        }

        int chain_id = node_id;
        for (int i = 0; i < (int)C_sup.size(); ++i) {
            int e = C_sup[i];
            int64_t limit = INF_CHECK;
            if ((int)best_k.size() == k_limit) limit = min(limit, best_k.top() - cur_val);
            if (global_limit != -1) limit = min(limit, global_limit - cur_val);
            if (limit <= 0) break;

            undo_log.clear();
            undo_log.push_back({2 * e, rcap[2 * e]});
            undo_log.push_back({2 * e + 1, rcap[2 * e + 1]});
            rcap[2 * e] = INF - total_w[e];
            int64_t delta = dinic(s, t, limit, -1, true);
            for (int idx = (int)undo_log.size() - 1; idx >= 0; --idx) {
                rcap[undo_log[idx].first] = undo_log[idx].second;
            }
            undo_log.clear();

            if (delta < limit) {
                int64_t val_0 = cur_val + delta;
                int q_e = (int)weights[e].size();
                for (int p = 0; p < q_e; ++p) {
                    int64_t val_p = val_0 + prefix_w[e][p];
                    if (!can_push(val_p)) break;
                    int child_id = (int)nodes.size();
                    nodes.push_back({chain_id, e, p, 2});
                    pq.push({val_p, true, child_id, 0});
                    record_push(val_p);
                }
            }

            if (i + 1 < (int)C_sup.size()) {
                if (eu[e] != s) dinic(eu[e], s, total_w[e], 1, false);
                if (ev[e] != t) dinic(t, ev[e], total_w[e], 0, false);
                rcap[2 * e] = 0;
                rcap[2 * e + 1] = 0;
                int next_chain = (int)nodes.size();
                nodes.push_back({chain_id, e, 0, 1});
                chain_id = next_chain;
            }
        }
    }

    bool get_cut(int rank, int64_t& out) {
        while ((int)cuts.size() <= rank) {
            if (pq.empty()) return false;
            PQItem cur = pq.top();
            pq.pop();
            cuts.push_back(cur.val);
            if ((int)cuts.size() >= k_limit) continue;
            if (cur.is_flow) {
                expand_flow(cur.id);
            } else {
                const auto& R = r_pools[cur.id];
                if (cur.idx + 1 < (int)R.size()) {
                    int64_t v1 = cur.val + R[cur.idx + 1];
                    if (can_push(v1)) {
                        pq.push({v1, false, cur.id, cur.idx + 1});
                        record_push(v1);
                    }
                    int64_t v2 = cur.val - R[cur.idx] + R[cur.idx + 1];
                    if (can_push(v2)) {
                        pq.push({v2, false, cur.id, cur.idx + 1});
                        record_push(v2);
                    }
                }
            }
        }
        out = cuts[rank];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, t, k;
    if (!(cin >> n >> m >> s >> t >> k)) return 0;
    --s;
    --t;

    vector<int> eu(m), ev(m);
    vector<int64_t> ew(m);
    for (int i = 0; i < m; ++i) {
        cin >> eu[i] >> ev[i] >> ew[i];
        --eu[i];
        --ev[i];
    }

    // 极小图直接 2^m 暴力
    if (m <= 20 && n <= 64) {
        vector<uint64_t> out_mask(n, 0);
        vector<int64_t> cuts;
        cuts.reserve(1 << m);
        uint64_t t_bit = 1ULL << t;
        uint64_t s_bit = 1ULL << s;

        auto dfs_small = [&](auto& self, int idx, int64_t cur_sum) -> void {
            if (idx == m) {
                uint64_t vis = s_bit, q = s_bit;
                while (q) {
                    int u = countr_zero(q);
                    q &= q - 1;
                    uint64_t nxt = out_mask[u] & ~vis;
                    if (nxt & t_bit) return;
                    vis |= nxt;
                    q |= nxt;
                }
                cuts.push_back(cur_sum);
                return;
            }
            self(self, idx + 1, cur_sum + ew[idx]);
            int u = eu[idx], v = ev[idx];
            uint64_t old = out_mask[u];
            out_mask[u] = old | (1ULL << v);
            self(self, idx + 1, cur_sum);
            out_mask[u] = old;
        };

        dfs_small(dfs_small, 0, 0);
        int cnt = (int)cuts.size();
        int take = min(cnt, k);
        if (take > 0) {
            nth_element(cuts.begin(), cuts.begin() + (take - 1), cuts.end());
            sort(cuts.begin(), cuts.begin() + take);
            for (int i = 0; i < take; ++i) cout << cuts[i] << '\n';
        }
        if (cnt < k) cout << -1 << '\n';
        return 0;
    }

    // 一般图预处理与分量拆分
    int64_t base_ans = 0;
    vector<int64_t> free_weights;
    struct Edge { int u, v; int64_t w; };
    vector<Edge> cand_edges;
    cand_edges.reserve(m);

    for (int i = 0; i < m; ++i) {
        if (eu[i] == s && ev[i] == t) {
            base_ans += ew[i];
        } else if (eu[i] == t || ev[i] == s) {
            free_weights.push_back(ew[i]);
        } else {
            cand_edges.push_back({eu[i], ev[i], ew[i]});
        }
    }

    vector<vector<int>> adj_fwd(n), adj_rev(n);
    for (const auto& e : cand_edges) {
        adj_fwd[e.u].push_back(e.v);
        adj_rev[e.v].push_back(e.u);
    }

    vector<uint8_t> reach_s(n, 0), reach_t(n, 0);
    {
        queue<int> q;
        reach_s[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj_fwd[u]) {
                if (!reach_s[v]) {
                    reach_s[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    {
        queue<int> q;
        reach_t[t] = 1;
        q.push(t);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj_rev[u]) {
                if (!reach_t[v]) {
                    reach_t[v] = 1;
                    q.push(v);
                }
            }
        }
    }

    auto is_alive = [&](int u) -> bool {
        if (u == s || u == t) return true;
        return reach_s[u] && reach_t[u];
    };

    vector<Edge> active_edges;
    vector<vector<int>> undir_adj(n);
    for (const auto& e : cand_edges) {
        if (is_alive(e.u) && is_alive(e.v)) {
            active_edges.push_back(e);
            if (e.u != s && e.v != t) {
                undir_adj[e.u].push_back(e.v);
                undir_adj[e.v].push_back(e.u);
            }
        } else {
            free_weights.push_back(e.w);
        }
    }

    vector<int> comp_id(n, -1);
    vector<vector<int>> comp_verts;
    for (int i = 0; i < n; ++i) {
        if (i != s && i != t && is_alive(i) && comp_id[i] == -1) {
            int cid = (int)comp_verts.size();
            comp_verts.emplace_back();
            queue<int> q;
            comp_id[i] = cid;
            q.push(i);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                comp_verts[cid].push_back(u);
                for (int v : undir_adj[u]) {
                    if (comp_id[v] == -1) {
                        comp_id[v] = cid;
                        q.push(v);
                    }
                }
            }
        }
    }

    int num_vcomps = (int)comp_verts.size();
    vector<vector<Edge>> comp_edges(num_vcomps);
    for (const auto& e : active_edges) {
        int cid = (e.u != s) ? comp_id[e.u] : comp_id[e.v];
        comp_edges[cid].push_back(e);
    }

    enum CompKind { KIND_FREE, KIND_PAIR, KIND_SINGLE, KIND_LM };
    deque<FreeComp> free_comps;
    deque<PairComp> pair_comps;
    deque<SingleComp> single_comps;
    deque<LawlerMurtyComp> lm_comps;

    struct CompRef {
        CompKind kind;
        int idx;
        int64_t c0;
    };
    vector<CompRef> comps;

    if (!free_weights.empty()) {
        free_comps.emplace_back();
        free_comps.back().init(std::move(free_weights));
        comps.push_back({KIND_FREE, (int)free_comps.size() - 1, 0});
    }

    vector<int> local_id(n, -1);
    for (int cid = 0; cid < num_vcomps; ++cid) {
        if (comp_verts[cid].size() == 1) {
            int u = comp_verts[cid][0];
            vector<int64_t> av, bv;
            for (const auto& e : comp_edges[cid]) {
                if (e.u == s && e.v == u) av.push_back(e.w);
                else if (e.u == u && e.v == t) bv.push_back(e.w);
            }
            if (av.size() == 1 && bv.size() == 1) {
                int64_t a = av[0], b = bv[0];
                if (a > b) swap(a, b);
                pair_comps.push_back({{a, b, a + b}});
                comps.push_back({KIND_PAIR, (int)pair_comps.size() - 1, 0});
            } else {
                single_comps.emplace_back();
                single_comps.back().init(std::move(av), std::move(bv));
                comps.push_back({KIND_SINGLE, (int)single_comps.size() - 1, 0});
            }
        } else {
            int sz = (int)comp_verts[cid].size();
            for (int i = 0; i < sz; ++i) local_id[comp_verts[cid][i]] = i + 1;
            local_id[s] = 0;
            local_id[t] = sz + 1;
            vector<tuple<int, int, int64_t>> mapped;
            mapped.reserve(comp_edges[cid].size());
            for (const auto& e : comp_edges[cid]) {
                mapped.emplace_back(local_id[e.u], local_id[e.v], e.w);
            }
            lm_comps.emplace_back();
            lm_comps.back().init(sz + 2, 0, sz + 1, k, mapped);
            comps.push_back({KIND_LM, (int)lm_comps.size() - 1, 0});
        }
    }

    auto get_comp_cut = [&](int c_idx, int rank, int64_t& out) -> bool {
        const auto& ref = comps[c_idx];
        switch (ref.kind) {
            case KIND_FREE:   return free_comps[ref.idx].get_cut(rank, out);
            case KIND_PAIR:   return pair_comps[ref.idx].get_cut(rank, out);
            case KIND_SINGLE: return single_comps[ref.idx].get_cut(rank, out);
            case KIND_LM:     return lm_comps[ref.idx].get_cut(rank, out);
        }
        return false;
    };

    if (comps.empty()) {
        cout << base_ans << '\n';
        if (k > 1) cout << -1 << '\n';
        return 0;
    }

    if (comps.size() == 1) {
        int printed = 0;
        for (int r = 0; r < k; ++r) {
            int64_t val = 0;
            if (!get_comp_cut(0, r, val)) break;
            cout << base_ans + val << '\n';
            ++printed;
        }
        if (printed < k) cout << -1 << '\n';
        return 0;
    }

    // 多分量合并
    struct ActiveComp {
        int64_t delta;
        int comp_idx;
        bool operator<(const ActiveComp& o) const { return delta < o.delta; }
    };
    int64_t base_sum = base_ans;
    vector<ActiveComp> active;
    active.reserve(comps.size());

    for (int i = 0; i < (int)comps.size(); ++i) {
        int64_t c0 = 0, c1 = 0;
        get_comp_cut(i, 0, c0);
        comps[i].c0 = c0;
        base_sum += c0;
        if (get_comp_cut(i, 1, c1)) {
            active.push_back({c1 - c0, i});
        }
    }
    sort(active.begin(), active.end());

    cout << base_sum << '\n';
    if (k == 1) return 0;
    if (active.empty()) {
        cout << -1 << '\n';
        return 0;
    }

    struct GlobalNode {
        int64_t d;
        int pos;
        int rank;
        bool operator>(const GlobalNode& o) const { return d > o.d; }
    };
    priority_queue<GlobalNode, vector<GlobalNode>, greater<GlobalNode>> gpq;
    priority_queue<int64_t> gbest;
    int g_lim = k - 1;

    auto g_can_push = [&](int64_t d) -> bool {
        if ((int)gbest.size() == g_lim && d >= gbest.top()) return false;
        return true;
    };
    auto g_push = [&](int64_t d, int pos, int rank) {
        if (!g_can_push(d)) return;
        gpq.push({d, pos, rank});
        if ((int)gbest.size() < g_lim) {
            gbest.push(d);
        } else {
            gbest.pop();
            gbest.push(d);
        }
    };

    g_push(active[0].delta, 0, 1);
    int printed = 1;
    while (printed < k && !gpq.empty()) {
        GlobalNode cur = gpq.top();
        gpq.pop();
        cout << base_sum + cur.d << '\n';
        ++printed;
        if (printed == k) break;

        int cid = active[cur.pos].comp_idx;
        int64_t c_rank = 0, c_next = 0;
        get_comp_cut(cid, cur.rank, c_rank);
        if (comps[cid].kind == KIND_LM && (int)gbest.size() == g_lim) {
            lm_comps[comps[cid].idx].global_limit = comps[cid].c0 + gbest.top();
        }
        if (get_comp_cut(cid, cur.rank + 1, c_next)) {
            g_push(cur.d - c_rank + c_next, cur.pos, cur.rank + 1);
        }
        if (cur.pos + 1 < (int)active.size()) {
            g_push(cur.d + active[cur.pos + 1].delta, cur.pos + 1, 1);
            if (cur.rank == 1) {
                g_push(cur.d - active[cur.pos].delta + active[cur.pos + 1].delta,
                       cur.pos + 1, 1);
            }
        }
    }

    if (printed < k) cout << -1 << '\n';
    return 0;
}
