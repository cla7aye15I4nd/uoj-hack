#include <bits/stdc++.h>
using namespace std;
const int N = 1.5e5 + 10;
const int M = 3e5 + 10;

inline int read() {
	char ch = getchar(); int x = 0, f = 1;
	while (!isdigit(ch)) {if (ch == '-') {f = -1;} ch = getchar();}
	while (isdigit(ch)) {x = (x << 3) + (x << 1) + ch - 48; ch = getchar();}
	return x * f;
}

struct Edge {
	int x, y, f;
}E[M];
int n, m, s, t, k;

namespace subtask1 {
	vector<int> ans, g[N];
	queue<int> q;
	bool vis[N];
	
	void solve() {
		for (int S = 0; S < (1 << m); ++S) {
			int res = 0;
			for (int i = 1; i <= n; ++i) g[i].clear(), vis[i] = false;
			for (int i = 0; i < m; ++i) {
				if ((S >> i) & 1) g[E[i + 1].x].push_back(E[i + 1].y);
				else res += E[i + 1].f;
			}
			vis[s] = true; q.push(s);
			while (!q.empty()) {
				int x = q.front(); q.pop();
				for (auto y : g[x]) {
					if (vis[y]) continue;
					q.push(y); vis[y] = true;
				}
			}
			if (!vis[t]) ans.push_back(res);
		}
		sort(ans.begin(), ans.end());
		if (ans.size() < k) {
			for (auto res : ans) printf("%d\n", res);
			puts("-1");
		}
		else for (int i = 0; i < k; ++i) printf("%d\n", ans[i]);
	}
}

namespace subtask2 {
	#define int long long
	
	struct node {
		int ans, pos, top;
		node (int a = 0, int b = 0, int c = 0) {ans = a; pos = b; top = c;}
		bool operator<(const node &tmp) const {return ans > tmp.ans;}
	};
	int val[N][2], top[N], cnt;
	pair<int, int> a[N];
	priority_queue<node> q;
	map< pair<int, int>, bool > mp;
	
	bool check() {
		if (m != 2 * n - 4) return false;
		for (int i = 1; i <= m; ++i) {
			if (E[i].x == s && E[i].y == t) return false;
			if (E[i].x != s && E[i].y != t) return false;
			if (mp[make_pair(E[i].x, E[i].y)]) return false;
			mp[make_pair(E[i].x, E[i].y)] = true;
		}
		return true;
	}
	
	void solve() {
		for (int i = 1; i <= m; ++i) {
			if (E[i].x == s) val[E[i].y][0] = E[i].f;
			else val[E[i].x][1] = E[i].f;
		}
		int ans = 0;
		for (int i = 1; i <= n; ++i) {
			if (i == s || i == t) continue;
			if (val[i][0] > val[i][1]) swap(val[i][0], val[i][1]);
			a[++cnt] = make_pair(val[i][1] - val[i][0], val[i][0]);
			ans += val[i][0];
		}
		sort(a + 1, a + 1 + cnt);
		printf("%lld\n", ans); k--;
		q.push(node(ans + a[1].first, 1, 1));
		while (k && !q.empty()) {
			node now = q.top(); q.pop();
			printf("%lld\n", now.ans); k--;
			if (now.top == 1) {
				q.push(node(now.ans + a[now.pos].second, now.pos, 2));
				if (now.pos < cnt) q.push(node(now.ans - a[now.pos].first + a[now.pos + 1].first, now.pos + 1, 1));
			}
			if (now.pos < cnt) q.push(node(now.ans + a[now.pos + 1].first, now.pos + 1, 1));
		}
		if (k) puts("-1");
	}
	
	#undef int
}

namespace subtask3 {
	#define INF 5e8
	const int P = 55;
	const int O = 1505;
	
	struct Gragh {
		struct edge {
			int to, nxt, f;
		}e[O << 1];
		int tot = 1, link[P], head[P], d[P], vis[P], in[O], S, T;
		queue<int> q;
		
		void ins(int x, int y, int f) {
			e[++tot].nxt = link[x]; e[tot].to = y; e[tot].f = f; link[x] = tot;
			e[++tot].nxt = link[y]; e[tot].to = x; e[tot].f = 0; link[y] = tot;
		}
		
		bool bfs() {
			for (int i = 1; i <= n; ++i) d[i] = -1;
			q.push(S); d[S] = 0;
			while (!q.empty()) {
				int x = q.front(); q.pop();
				head[x] = link[x];
				for (int i = link[x]; i; i = e[i].nxt) {
					int y = e[i].to;
					if (d[y] == -1 && e[i].f) {
						d[y] = d[x] + 1;
						q.push(y);
					}
				}
			}
			return d[T] != -1;
		}
		
		int dinic(int x, int flow) {
			if (x == T) return flow;
			int k, res = 0;
			for (int &i = head[x]; i; i = e[i].nxt) {
				int y = e[i].to;
				if (d[y] == d[x] + 1 && e[i].f) {
					k = dinic(y, min(flow, e[i].f));
					e[i].f -= k; e[i ^ 1].f += k;
					res += k; flow -= k;
					if (res >= INF) return res;
					if (!flow) break;
				}
			}
			if (!res) d[x] = -1;
			return res;
		}
		
		int get_flow() {
			int res = 0, tmp;
			while (bfs()) {
				tmp = dinic(S, INF);
				res += tmp;
				if (res >= INF) return res;
			}
			return res;
		}
		
		void dfs(int x) {
			vis[x] = true;
			for (int i = link[x]; i; i = e[i].nxt) {
				int y = e[i].to;
				if (!vis[y] && e[i].f) dfs(y);
			}
		}
		
		void work() {
			for (int i = 1; i <= n; ++i) vis[i] = false;
			for (int i = 1; i <= m; ++i) in[i] = false;
			dfs(S);
			for (int i = 1; i <= m; ++i) in[i] = (!e[i << 1].f && vis[E[i].x] && !vis[E[i].y]);
		}
	}mem, G, Gr;
	struct node {
		int ans, mn, pos;
		bool mst[O], stp[O], visx[P], visy[P];
		
		bool operator<(const node &tmp) const {return ans > tmp.ans;}
		
		void work() {
			G = mem; G.S = s; G.T = t; ans = 0;
			for (int i = 1; i <= m; ++i) {
				if (mst[i]) {
					ans += E[i].f;
					G.e[i << 1].f = G.e[i << 1 | 1].f = 0;
				}
				else if (stp[i]) G.e[i << 1].f = INF;
			}
			ans += G.get_flow(); G.work();
			mn = INF; int tmp;
			for (int i = 1; i <= n; ++i) visx[i] = visy[i] = false;
			for (int i = 1; i <= m; ++i) {
				if (mst[i] || stp[i]) continue;
				if (G.in[i]) {
					if (!visx[E[i].x]) {
						visx[E[i].x] = true;
						Gr = G; Gr.S = s; Gr.T = E[i].x;
						tmp = Gr.get_flow();
						if (tmp < mn) mn = tmp, pos = i;
					}
					if (!visy[E[i].y]) {
						visy[E[i].y] = true;
						Gr = G; Gr.S = E[i].y; Gr.T = t;
						tmp = Gr.get_flow();
						if (tmp < mn) mn = tmp, pos = i;
					}
				}
				else if (E[i].f < mn) mn = E[i].f, pos = i;
			}
			ans += mn;
		}
	}now, nxta, nxtb;
	priority_queue<node> q;
	
	void solve() {
		for (int i = 1; i <= m; ++i) mem.ins(E[i].x, E[i].y, E[i].f);
		G = mem; G.S = s; G.T = t; int ans = G.get_flow();
		printf("%d\n", ans); k--;
		now.work();
		if (now.ans < INF) q.push(now);
		while (k && !q.empty()) {
			now = q.top(); q.pop();
			printf("%d\n", now.ans); k--;
			nxta = now; nxta.mst[nxta.pos] = true; nxta.work(); if (nxta.ans < INF) q.push(nxta);
			nxtb = now; nxtb.stp[nxtb.pos] = true; nxtb.work(); if (nxtb.ans < INF) q.push(nxtb);
		}
		if (k) puts("-1");
	}
	
	#undef INF
}

int main() {
	n = read(); m = read(); s = read(); t = read(); k = read();
	for (int i = 1; i <= m; ++i) E[i].x = read(), E[i].y = read(), E[i].f = read();
	if (subtask2 :: check()) subtask2 :: solve();
	else if (m <= 20) subtask1 :: solve();
	else subtask3 :: solve();
	return 0;
}
