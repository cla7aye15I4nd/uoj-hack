#include <bits/stdc++.h>

using namespace std;

const int MaxSize = 1 << 20;

struct FastIO {
	char ibuf[MaxSize], *p1, *p2, obuf[MaxSize], *p;
	FastIO() : p1(ibuf), p2(ibuf), p(obuf) {}
	~FastIO() { fwrite(obuf, 1, p - obuf, stdout); }

	#define gc() (p1 == p2 && (p2 = (p1 = ibuf) + fread(ibuf, 1, MaxSize, stdin), p1 == p2) ? EOF : *p1++)
	#define pc(c) (p - obuf == MaxSize && (fwrite(obuf, 1, MaxSize, stdout), p = obuf), *p++ = (c))

	inline FastIO& operator >> (char& c) {
		return c = gc(), *this;
	}
	inline FastIO& operator >> (string& s) {
		s.clear();
		int c = gc();
		for (; !isspace(c); c = gc()) s += c;
		return *this;
	}
	template<typename T>
	inline FastIO& operator >> (T& x) {
		x = 0;
		int f = 1, c = gc();
		for (; !isdigit(c); c = gc()) if (c == '-') f = -1;
		for (; isdigit(c); c = gc()) x = x * 10 + (c ^ 48);
		return x *= f, *this;
	}
	inline FastIO& operator << (const char& c) {
		return pc(c), *this;
	}
	inline FastIO& operator << (const string& s) {
		for (const char& c : s) pc(c);
		return *this;
	}
	template<typename T>
	inline FastIO& operator << (T x) {
		bool neg = x < 0;
		static int stk[40];
		int top = 0;
		do stk[++top] = x % 10;
		while (x /= 10);
		if (neg) {
			pc('-');
			while (top) pc((-stk[top--]) ^ 48);
		} else
			while (top) pc(stk[top--] ^ 48);
		return *this;
	}
} __io__;

#define cin __io__
#define cout __io__

struct Graph {
	int n;
	vector<vector<int>> e;
	Graph(int n) : n(n), e(n) {}
	void add(int u, int v) {
		e[u].push_back(v);
		e[v].push_back(u);
	}
	pair<int, vector<int>> match() {
		vector<int> mat(n, -1), pre(n), col(n), dep(n), f(n);
		auto find = [&](int x) {
			while (f[x] != x) {
				x = f[x] = f[f[x]];
			}
			return x;
		};
		auto lca = [&](int x, int y) {
			x = find(x);
			y = find(y);
			while (x != y) {
				if (dep[x] < dep[y]) {
					swap(x, y);
				}
				x = find(pre[mat[x]]);
			}
			return x;
		};
		queue<int> q;
		auto blossom = [&](int x, int y, int p) {
			while (find(x) != p) {
				pre[x] = y;
				y = mat[x];
				if (col[y] == 1) {
					col[y] = 0;
					q.push(y);
				}
				f[x] = f[y] = p;
				x = pre[y];
			}
		};
		auto augment = [&](int s) {
			fill(col.begin(), col.end(), -1);
			iota(f.begin(), f.end(), 0);
			col[s] = 0;
			dep[s] = 0;
			while (!q.empty()) {
				q.pop();
			}
			q.push(s);
			while (!q.empty()) {
				int u = q.front();
				q.pop();
				for (int v : e[u]) {
					if (col[v] == -1) {
						pre[v] = u;
						if (mat[v] == -1) {
							for (int x = v; x != -1; ) {
								mat[x] = pre[x];
								swap(x, mat[pre[x]]);
							}
							return true;
						}
						col[v] = 1;
						col[mat[v]] = 0;
						dep[mat[v]] = dep[find(u)] + 1;
						q.push(mat[v]);
					} else if (col[v] == 0 && find(u) != find(v)) {
						int p = lca(u, v);
						blossom(u, v, p);
						blossom(v, u, p);
					}
				}
			}
			return false;
		};
		int cnt = 0;
		for (int i = 0; i < n; i++) {
			if (mat[i] == -1) {
				cnt += augment(i);
			}
		}
		return {cnt, mat};
	}
};

int main() {
	int n, m;
	cin >> n >> m;
	Graph G(n);
	for (int u, v; m--; ) {
		cin >> u >> v;
		u--, v--;
		G.add(u, v);
	}
	auto res = G.match();
	cout << res.first << '\n';
	for (int i = 0; i < n; i++) {
		cout << res.second[i] + 1 << ' ';
	}
	cout << '\n';
	return 0;
}
