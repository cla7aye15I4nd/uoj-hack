#include <algorithm>
#include <cstring>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>
#define ll long long
using namespace std;
int n, m, s, t, k;
vector<tuple<int, int, int>> e;
int tot;
namespace A {
vector<int> v[11];
int vis[11];
bool dfs(int x) {
  if (x == t)
    return 1;
  vis[x] = 1;
  for (auto to : v[x]) {
    if (!vis[to] && dfs(to))
      return 1;
  }
  return 0;
}
void solve() {
  vector<ll> ans;
  for (int i = 0; i < (1 << e.size()); i++) {
    for (int j = 1; j <= n; j++)
      v[j].clear(), vis[j] = 0;
    ll sum = 0;
    for (int j = 0; j < e.size(); j++) {
      if ((i >> j) & 1) {
        sum += get<2>(e[j]);
      } else {
        v[get<0>(e[j])].push_back(get<1>(e[j]));
      }
    }
    if (!dfs(s))
      ans.push_back(sum);
  }
  sort(ans.begin(), ans.end());
  for (auto x : ans) {
    cout << x << '\n';
    if (++tot == k)
      exit(0);
  }
  cout << -1 << '\n';
}
} // namespace A
namespace B {
#define N 60
#define M 1600
struct node {
  vector<int> tag;
  ll v;
  int id;
  bool operator<(const node &t) const { return v > t.v; }
};
int head[N], cur[N], nxt[M << 1], to[M << 1], lim[M << 1], dep[M << 1], S, T,
    cnt;
bool bfs() {
  memset(dep, -1, sizeof(int) * (n + 1));
  memcpy(cur, head, sizeof(int) * (n + 1));
  dep[S] = 0;
  queue<int> q;
  q.push(S);
  bool flag = 0;
  while (!q.empty()) {
    int x = q.front();
    q.pop();
    flag |= (x == T);
    for (int i = head[x]; i; i = nxt[i]) {
      if (lim[i] && dep[to[i]] == -1) {
        dep[to[i]] = dep[x] + 1;
        q.push(to[i]);
      }
    }
  }
  return flag;
}
int dfs(int x, int flow) {
  if (x == T)
    return flow;
  int used = 0;
  for (int i = cur[x]; i && flow; i = nxt[i]) {
    cur[x] = i;
    if (lim[i] && dep[to[i]] == dep[x] + 1) {
      int v = dfs(to[i], min(flow, lim[i]));
      lim[i] -= v, lim[i ^ 1] += v, flow -= v, used += v;
    }
  }
  return used;
}
#define inf 1000000000
ll dinic() {
  ll ans = 0;
  while (bfs())
    ans += dfs(S, inf);
  return ans;
}
void add(int a, int b, int l, bool rev = false) {
  nxt[++cnt] = head[a];
  to[cnt] = b;
  lim[cnt] = l;
  head[a] = cnt;
  if (!rev)
    add(b, a, 0, true);
}
int load(node c) {
  cnt = 1;
  memset(head, 0, sizeof(int) * (n + 1));
  int sum = 0;
  for (int i = 0; i < m; i++) {
    if (c.tag[i] == 2)
      add(get<0>(e[i]), get<1>(e[i]), inf);
    else if (c.tag[i] == 1)
      sum += get<2>(e[i]);
    else if (c.tag[i] == 0)
      add(get<0>(e[i]), get<1>(e[i]), get<2>(e[i]));
  }
  return sum;
}
int tmp[M << 1], lstdep[N], vis[N];
void cal(node &c) {
  ll sum = load(c);
  S = s, T = t;
  sum += dinic();
  c.v = inf;
  memcpy(tmp, lim, sizeof(int) * (cnt + 1));
  memcpy(lstdep, dep, sizeof(int) * (n + 1));
  memset(vis, 0, sizeof(int) * (n + 1));
  for (int i = 0; i < m; i++) {
    if (!c.tag[i]) {
      if ((lstdep[get<0>(e[i])] != -1) && (lstdep[get<1>(e[i])] == -1)) {
        auto [a, b, l] = e[i];
        if (lstdep[a] == -1)
          swap(a, b);
        ll cur = inf;
        if (!vis[a]) {
          memcpy(lim, tmp, sizeof(int) * (cnt + 1));
          S = s, T = a;
          if (S != T)
            cur = min(cur, dinic());
        }
        if (!vis[b]) {
          memcpy(lim, tmp, sizeof(int) * (cnt + 1));
          S = b, T = t;
          if (S != T)
            cur = min(cur, dinic());
        }
        vis[a] = vis[b] = 1;
        if (sum + cur < c.v) {
          c.v = sum + cur, c.id = i;
        }
      } else {
        if (sum + get<2>(e[i]) < c.v) {
          c.v = sum + get<2>(e[i]), c.id = i;
        }
      }
    }
  }
}
priority_queue<node> p;
void solve() {
  node cur = {vector<int>(m, 0), 0};
  load(cur);
  S = s, T = t;
  ll ans = dinic();
  cout << ans << '\n';
  if (++tot == k)
    exit(0);

  cal(cur);
  if (cur.v < inf)
    p.push(cur);

  while (!p.empty()) {
    node c = p.top();
    p.pop();
    cout << c.v << '\n';
    if (++tot == k)
      exit(0);

    int tmp = c.id;
    c.tag[tmp] = 1;
    cal(c);
    if (c.v < inf)
      p.push(c);

    c.tag[tmp] = 2;
    cal(c);
    if (c.v < inf)
      p.push(c);
  }
  cout << -1 << '\n';
}
} // namespace B
namespace C {
vector<int> v[160000];
void solve() {
  ll ans = 0;
  for (auto [a, b, l] : e) {
    if (a == s)
      v[b].push_back(l);
    else
      v[a].push_back(l);
  }
  sort(v + 1, v + n + 1, [&](auto x, auto y) { return x.size() > y.size(); });
  n -= 2;
  for (int i = 1; i <= n; i++) {
    if (v[i][0] > v[i][1])
      swap(v[i][0], v[i][1]);
    ans += v[i][0];
  }
  cout << ans << '\n';
  if (++tot == k)
    exit(0);
  if (n) {
    sort(v + 1, v + n + 1,
         [&](auto x, auto y) { return x[1] - x[0] < y[1] - y[0]; });
    struct node {
      int p, c;
      ll v;
      bool operator<(const node &t) const { return v > t.v; }
    };
    priority_queue<node> p;
    p.push({1, 1, ans + v[1][1] - v[1][0]});
    while (!p.empty()) {
      node c = p.top();
      p.pop();
      cout << c.v << '\n';
      if (++tot == k)
        exit(0);
      if (c.p != n) {
        p.push({c.p + 1, 1, c.v + v[c.p + 1][1] - v[c.p + 1][0]});
      }
      if (c.c == 1) {
        p.push({c.p, 2, c.v + v[c.p][0]});
      }
      if (c.p != n && c.c == 1) {
        p.push({c.p + 1, 1,
                c.v + v[c.p + 1][1] - v[c.p + 1][0] - (v[c.p][1] - v[c.p][0])});
      }
    }
  }
  cout << -1 << '\n';
}
} // namespace C
int main() {
  //   freopen("ex_kcut3.in", "r", stdin);
  //   freopen("kcut3.out", "w", stdout);
  cin.tie(0)->sync_with_stdio(0);
  cin >> n >> m >> s >> t >> k;
  bool flag = n <= 50 && m <= 1500 && k <= 100;
  for (int i = 1; i <= m; i++) {
    int a, b, l;
    cin >> a >> b >> l;
    e.push_back({a, b, l});
    flag &= l <= 65536;
  }
  if (n <= 10 && m <= 20) {
    A::solve();
  } else if (flag) {
    B::solve();
  } else {
    C::solve();
  }
  return 0;
}
