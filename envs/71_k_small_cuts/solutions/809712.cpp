#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>

using namespace std;

typedef long long s64;

const int BufL = 8000000;

char buf[BufL], *ins = buf, *outs = buf;

inline int getint()
{
	while (*ins < '0' || *ins > '9')
		++ins;

	int res = 0;
	while (*ins >= '0' && *ins <= '9')
		res = res * 10 + *ins++ - '0';
	return res;
}
inline void putint(int x)
{
	if (!x)
		*outs++ = '0';
	else
	{
		char s_pool[10], *s = s_pool;
		for (; x; x /= 10)
			*s++ = x % 10 + '0';

		while (s-- != s_pool)
			*outs++ = *s;
	}
	*outs++ = '\n';
}
inline void puts64(s64 x)
{
	if (!x)
		*outs++ = '0';
	else
	{
		char s_pool[18], *s = s_pool;
		for (; x; x /= 10)
			*s++ = x % 10 + '0';

		while (s-- != s_pool)
			*outs++ = *s;
	}
	*outs++ = '\n';
}

inline bool tension(int &a, const int &b)
{
	if (b < a)
	{
		a = b;
		return true;
	}
	return false;
}

const int MaxAllN = 150001;
const int MaxAllM = 300001;

const int INF = 0x3f3f3f3f;

int n, m, vS, vT, rk;
int eu[MaxAllM], ev[MaxAllM], ew[MaxAllM];

namespace Task1
{
	const int MaxN = MaxAllN;
	const int MaxM = MaxAllM;
	const int MaxRK = 500001;

	pair<int, int> a[MaxN];

	inline bool check()
	{
		if (m != 2 * n - 4)
			return false;

		for (int i = 0; i != m; ++i)
		{
			if (eu[i] == vS)
			{
				if (ev[i] == vT || a[ev[i]].first)
					return false;
				else
					a[ev[i]].first = ew[i];
			}
			else if (ev[i] == vT)
			{
				if (a[eu[i]].second)
					return false;
				else
					a[eu[i]].second = ew[i];
			}
			else
				return false;
		}
		return true;
	}

	struct item
	{
		int u;
		s64 w;
		bool t;

		friend inline bool operator<(const item &lhs, const item &rhs)
		{
			return lhs.w > rhs.w;
		}
	};

	int q_n;
	item q[MaxRK << 1];

	inline void push_q(const int &u, const s64 &w, bool t)
	{
		int cur = ++q_n;
		q[cur] = (item){u, w, t};

		while (cur != 1)
		{
			int fa = cur >> 1;
			if (q[cur] < q[fa])
				break;
			else
			{
				swap(q[fa], q[cur]);
				cur = fa;
			}
		}
	}

	inline void solve()
	{
		int tn = 0;
		for (int u = 1; u <= n; ++u)
			if (u != vS && u != vT)
				a[++tn] = make_pair(abs(a[u].first - a[u].second), min(a[u].first, a[u].second));

		sort(a + 1, a + tn + 1);

		s64 res = 0ll;
		for (int i = 1; i <= tn; ++i)
			res += a[i].second;

		puts64(res);
		push_q(1, res + a[1].first, false);
		while (--rk)
		{
			if (!q_n)
			{
				*outs++ = '-', *outs++ = '1';
				return;
			}

			item cur = q[1];
			pop_heap(q + 1, q + q_n-- + 1);

			int u = cur.u;
			s64 w = cur.w;
			puts64(w);

			if (!cur.t)
			{
				if (u != tn)
				{
					push_q(u + 1, w - a[u].first + a[u + 1].first, false);
					push_q(u + 1, w + a[u + 1].first, false);
				}
				push_q(u, w + a[u].second, true);
			}
			else
			{
				if (u != tn)
					push_q(u + 1, w + a[u + 1].first, false);
			}
		}
	}
}

namespace Task2
{
	const int MaxN = 11;
	const int MaxM = 21;
	const int MaxS = 1 << 20;

	int nE, adj[MaxN];
	int next[MaxM], go[MaxM];

	inline void adj_init()
	{
		nE = 0;
		memset(adj + 1, 0, n << 2);
	}
	inline void addEdge(const int &u, const int &v)
	{
		next[++nE] = adj[u], go[adj[u] = nE] = v;
	}

	int li_n = 0;
	int li[MaxS];

	inline bool bfs()
	{
		int q_n = 1;
		bool book[MaxN] = {};
		int q[MaxN];
		book[q[1] = vS] = true;
		for (int i = 1; i <= q_n; ++i)
		{
			int u = q[i];
			for (int e = adj[u]; e; e = next[e])
			{
				int v = go[e];
				if (!book[v])
				{
					if (v == vT)
						return false;
					book[q[++q_n] = v] = true;
				}
			}
		}
		return true;
	}

	bool valid[MaxS];

	inline void solve()
	{
		for (int s = (1 << m) - 1; ~s; --s)
		{
			adj_init();
			valid[s] = true;

			int sum = 0;
			for (int i = 0; i != m; ++i)
			{
				if (s >> i & 1)
					sum += ew[i];
				else
				{
					addEdge(eu[i], ev[i]);
					if (!valid[1 << i | s])
					{
						valid[s] = false;
						break;
					}
				}
			}

			if (!valid[s])
				continue;

			if (bfs())
				li[li_n++] = sum;
			else
				valid[s] = false;
		}

		sort(li, li + li_n);

		for (int i = 0; i != rk && i <= li_n; ++i)
		{
			if (i == li_n)
				*outs++ = '-', *outs++ = '1';
			else
				putint(li[i]);
		}
	}
}
namespace Task3
{
	const int MaxN = 55;
	const int MaxRK = 105;
	const int MaxM = 3005;
	const int INF = 150000000;

	int E = 1, info[MaxN];
	int next[MaxM], go[MaxM], cap[MaxM];

	inline void addEdge(const int &u, const int &v, const int &w) {
		next[++E] = info[u], go[info[u] = E] = v, cap[E] = w;
		next[++E] = info[v], go[info[v] = E] = u, cap[E] = 0;
	}

	int vFS, vFT, cur[MaxN];
	int dist[MaxN], que[MaxN];
	int bak[MaxM];

	inline void backup() {
		for (int i = 2; i <= E; ++i)
			bak[i] = cap[i];
	}
	inline void recover() {
		for (int i = 2; i <= E; ++i)
			cap[i] = bak[i];
	}

	inline bool calcDist() {
		int t = 1;
		memset(dist, -1, sizeof(dist));
		dist[que[1] = vFS] = 0, cur[vFS] = info[vFS];
		for (int i = 1; i <= t; ++i) {
			int u = que[i];
			for (int j = info[u]; j; j = next[j]) {
				int v = go[j];
				if (!~dist[v] && cap[j]) {
					dist[v] = dist[u] + 1;
					cur[que[++t] = v] = info[v];
					if (v == vFT) return true;
				}
			}
		}
		return false;
	}

	inline int dfs(const int &u, const int &flow) {
		if (u == vFT || !flow)
			return flow;
		int res = 0;
		for (int &i = cur[u]; i; i = next[i]) {
			int v = go[i];
			if (cap[i] && dist[v] > dist[u]) {
				int d = dfs(v, min(cap[i], flow - res));
				if (d) {
					cap[i] -= d, cap[i ^ 1] += d;
					if ((res += d) == flow)
						break;
				}
			}
		}
		if (res != flow) dist[u] = -1;
		return res;
	}

	bool type[MaxN];
	int f[MaxN];

	struct Item {
		int first, second, choice;
		bool fixed[MaxM >> 1], force[MaxM >> 1];

		inline bool init() {
			memset(fixed, 0, sizeof(fixed));
			memset(force, 0, sizeof(force));
			return calc();
		}

		inline int build() {
			int res = 0; E = 1;
			memset(info, 0, sizeof(info));
			for (int i = 0; i != m; ++i) {
				if (!fixed[i])
					addEdge(eu[i], ev[i], ew[i]);
				else if (!force[i])
					addEdge(eu[i], ev[i], INF);
				else
					res += ew[i];
			}
			return res;
		}

		inline int dinic(int S, int T, int lim = INF) {
			int res = 0;
			if ((vFS = S) == (vFT = T))
				return -1;
			while (res < lim && calcDist())
				res += dfs(vFS, lim - res);
			return res;
		}

		inline bool calc() {
			first = build() + dinic(vS, vT);
			if (first >= INF) return false;
			calcDist(), choice = -1;
			for (int i = 1; i <= n; ++i) {
				type[i] = dist[i] != -1;
				f[i] = -1;
			}
			backup();
			second = INF - first;
			for (int i = 0; i != m; ++i)
				if (!fixed[i]) {
					int res, u = eu[i], v = ev[i];
					if (!type[u] || type[v])
						res = ew[i];
					else {
						if (!~f[u]) {
							recover();
							f[u] = dinic(vS, u, second);
							if (!~f[u]) f[u] = INF;
						}
						if (!~f[v]) {
							recover();
							f[v] = dinic(v, vT, second);
							if (!~f[v]) f[v] = INF;
						}
						res = min(f[u], f[v]);
					}
					if (res < second) {
						second = res;
						choice = i;
					}
				}
			if (!~choice)
				return false;
			else {
				second += first;
				return true;
			}
		}
	};

	int size = 0, tot = 0;
	int tmp = -1, heap[MaxRK];
	Item h[MaxRK];

	inline bool cmp(const int &x, const int &y) {
		return h[x].second > h[y].second;
	}

	inline void push(const Item &p) {
		int x = ~tmp ? tmp : tot++;
		tmp = -1, h[x] = p, heap[++size] = x;
		int cur = size;
		while (cur != 1) {
			int last = cur >> 1;
			if (cmp(heap[cur], heap[last]))
				break;
			else {
				swap(heap[cur], heap[last]);
				cur >>= 1;
			}
		}
	}

	inline void solve() {
		Item p;
		if (p.init()) push(p);
		putint(p.first);
		while (--rk) {
			if (!size) {
				*outs++ = '-', *outs++ = '1';
				break;
			}
			tmp = heap[1], p = h[tmp];
			pop_heap(heap + 1, heap + size-- + 1, cmp);
			putint(p.second);
			int x = p.choice;
			p.fixed[x] = true;
			p.force[x] = true;
			if (p.calc()) push(p);
			p.force[x] = false;
			if (p.calc()) push(p);
		}
	}
}

int main()
{
	fread(buf, 1, BufL, stdin);
	n = getint(), m = getint();
	vS = getint(), vT = getint();
	rk = getint();
	for (int i = 0; i != m; ++i)
		eu[i] = getint(), ev[i] = getint(), ew[i] = getint();

	if (Task1::check())
		Task1::solve();
	else if (n <= 10 && m <= 20)
		Task2::solve();
	else
		Task3::solve();

	fwrite(buf, 1, outs - buf, stdout);
	return 0;
}
