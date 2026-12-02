#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

void solve() {
  int n, m;
  cin >> n >> m;

  vector<int> is_black(n + 1, 0);
  vector<int> ans(n + 1, 0);

  for (int i = 0; i < m; i++) {
    int x;
    cin >> x;
    is_black[x] = 1;
    ans[x] = -1;
  }

  vector<vector<pair<int, int>>> g(n + 1);
  for (int i = 1; i < n; i++) {
    int u, v, l;
    cin >> u >> v >> l;
    g[u].push_back({v, l});
    g[v].push_back({u, l});
  }

  auto farthest_black = [&](int start) {
    vector<i64> dist(n + 1, -1);
    vector<int> parent(n + 1, 0);
    stack<int> st;
    st.push(start);
    dist[start] = 0;

    pair<i64, int> best = {-1, -1};

    while (!st.empty()) {
      int u = st.top();
      st.pop();

      if (is_black[u]) {
        best = max(best, {dist[u], u});
      }

      for (auto [v, w] : g[u]) {
        if (v == parent[u]) {
          continue;
        }
        parent[v] = u;
        dist[v] = dist[u] + w;
        st.push(v);
      }
    }

    return best;
  };

  int s = farthest_black(1).second;
  auto [diam, t] = farthest_black(s);

  vector<int> parent(n + 1, 0), parent_w(n + 1, 0);
  vector<i64> dist_s(n + 1, -1);
  stack<int> st;
  st.push(s);
  dist_s[s] = 0;

  while (!st.empty()) {
    int u = st.top();
    st.pop();
    for (auto [v, w] : g[u]) {
      if (v == parent[u]) {
        continue;
      }
      parent[v] = u;
      parent_w[v] = w;
      dist_s[v] = dist_s[u] + w;
      st.push(v);
    }
  }

  vector<int> path;
  for (int x = t; x != 0; x = parent[x]) {
    path.push_back(x);
    if (x == s) {
      break;
    }
  }
  reverse(path.begin(), path.end());

  vector<i64> path_dist;
  for (int x : path) {
    path_dist.push_back(dist_s[x]);
  }

  vector<int> siz(n + 1, 0), tsiz(n + 1, 0);
  vector<i64> dep(n + 1, 0), root_dist(n + 1, 0);
  const i64 neg = -(1LL << 60);

  auto calc = [&](int root, int ban, i64 target) {
    vector<int> order;
    vector<int> par(n + 1, 0);

    stack<int> st;
    st.push(root);
    par[root] = ban;
    root_dist[root] = 0;

    while (!st.empty()) {
      int u = st.top();
      st.pop();
      order.push_back(u);

      for (auto [v, w] : g[u]) {
        if (v == par[u]) {
          continue;
        }
        par[v] = u;
        root_dist[v] = root_dist[u] + w;
        st.push(v);
      }
    }

    reverse(order.begin(), order.end());

    for (int u : order) {
      siz[u] = is_black[u];
      tsiz[u] = (is_black[u] && root_dist[u] == target);
      dep[u] = is_black[u] ? 0 : neg;

      for (auto [v, w] : g[u]) {
        if (par[v] == u) {
          siz[u] += siz[v];
          tsiz[u] += tsiz[v];
          dep[u] = max(dep[u], dep[v] + w);
        }
      }
    }
  };

  auto apply = [&](int root, int ban, int all_outer, int extra) {
    stack<pair<int, int>> st;
    st.push({root, ban});

    while (!st.empty()) {
      auto [u, fa] = st.top();
      st.pop();

      if (siz[u] == 0) {
        continue;
      }

      if (!is_black[u]) {
        ans[u] = siz[u] + (tsiz[u] == all_outer ? extra : 0);
      }

      for (auto [v, w] : g[u]) {
        if (v == fa) {
          continue;
        }
        st.push({v, u});
      }
    }
  };

  int mid = 0;
  while (mid < (int)path.size() && path_dist[mid] * 2 < diam) {
    mid++;
  }

  if (path_dist[mid] * 2 == diam) {
    int center = path[mid];
    i64 radius = path_dist[mid];

    if (!is_black[center]) {
      ans[center] = m;
    }

    calc(center, 0, radius);

    int long_cnt = 0;
    int side_black = is_black[center];

    for (auto [v, w] : g[center]) {
      bool is_long = (dep[v] + w == radius);
      if (is_long) {
        long_cnt++;
      } else {
        side_black += siz[v];
      }
    }

    for (auto [v, w] : g[center]) {
      bool is_long = (dep[v] + w == radius);
      int extra = 0;
      if (long_cnt == 2 && is_long) {
        extra = m - siz[v] - side_black;
      }
      apply(v, center, tsiz[v], extra);
    }
  } else {
    int left = path[mid - 1];
    int right = path[mid];

    i64 left_radius = path_dist[mid - 1];
    i64 right_radius = diam - path_dist[mid];

    calc(left, right, left_radius);
    calc(right, left, right_radius);

    apply(left, right, tsiz[left], m - siz[left]);
    apply(right, left, tsiz[right], m - siz[right]);
  }

  int best = -1;
  int cnt = 0;

  for (int i = 1; i <= n; i++) {
    if (is_black[i]) {
      continue;
    }
    if (ans[i] > best) {
      best = ans[i];
      cnt = 1;
    } else if (ans[i] == best) {
      cnt++;
    }
  }

  cout << best << ' ' << cnt << '\n';
}

int main() {
  cin.tie(0)->sync_with_stdio(0);

  solve();

  return 0;
}
