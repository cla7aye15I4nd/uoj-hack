#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
const int N = 1e5 + 5;
int n, m;
int h[N], e[N * 2], ne[N * 2], idx;
long long w[N * 2];
vector<pair<int, long long> > G[N];
bool is[N];
int hv[N];
int sz[N];
void add(int a, int b, int c) {
	e[idx] = b, w[idx] = c, ne[idx] = h[a], h[a] = idx++;
}
void dfs(int x, int fa) {
	sz[x] = is[x];
	for (int i = h[x]; ~i; i = ne[i]) {
		int j = e[i];
		if (j == fa) continue;
		dfs(j, x);
		if (sz[j]) {
			G[x].push_back(mp(j, w[i]));
			G[j].push_back(mp(x, w[i])); 
			sz[x] += sz[j];
		}
	}
}
int S, T;
long long maxn;
void dfs1(int x, int fa, long long dep, int &w) {
	if (dep > maxn) maxn = dep, w = x;
	for (auto j : G[x]) {
		if (j.x == fa) continue;
		dfs1(j.x, x, dep + j.y, w);
	}
}
bool IS[N];
int a[N], k;
long long len[N];
long long sum;
bool find(int x, int fa, int T) {
	if (x == T) {
		a[++k] = x;
		IS[x] = 1;
		return 1;
	}
	for (auto j : G[x]) {
		if (j.x == fa) continue;
		if (find(j.x, x, T)) {
			len[k] = j.y;
			a[++k] = x;
			sum += j.y;
			IS[x] = 1;
			return 1;
		}
	}
	return 0;
}
long long val[N];
int cnt[N];
int sz1[N], son[N];
long long lft[N], rgt[N];
void dfs2(int x, int fa) {
	sz1[x] = is[x];
	for (auto j : G[x]) {
		if (j.x == fa) continue;
		if (IS[j.x]) continue;
		dfs2(j.x, x);
		if (val[x] == val[j.x] + j.y) cnt[x]++;
		else {
			if (val[x] < val[j.x] + j.y) {
				val[x] = val[j.x] + j.y;
				cnt[x]++;
				son[x] = j.x;
			}
		}
		sz1[x] += sz1[j.x];
	}
}
int ans[N];
int pre[N], suf[N];
int ans1[N];
int b[N];
int rt;
int main() {
//	assert(freopen("tree.in", "r", stdin));
//	assert(freopen("tree.out", "w", stdout));
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof(h));
	cin >> n >> m;
	For(i, 1, m) {
		int x;
		cin >> x;
		is[x] = 1;
		rt = x;
	}
	For(i, 1, n - 1) {
		int a, b, c;
		cin >> a >> b >> c;
		assert(c > 0);
		add(a, b, c), add(b, a, c);
	} 
	dfs(rt, 0);
	maxn = 0;
	dfs1(rt, 0, 0, S);
	maxn = 0;
	dfs1(S, 0, 0, T);
//	cout << S << ' ' << T << '\n';
	assert(find(S, 0, T));
	assert(is[S]);
	assert(is[T]);
//	cout << S << ' ' << T << '\n';
//	For(i, 1, k) cout << a[i] << ' ';
//	cout << '\n';
//	For(i, 1, k) cout << len[i] << ' ';
//	cout << '\n';
	For(i, 1, k) dfs2(a[i], 0);
	int L = 0;
	long long now = 0;
	now = 0;
	For(i, 1, k) {
		lft[i] = now;
		now += len[i];
	}
	now = 0;
	Dec(i, k, 1) {
		rgt[i] = now;
		now += len[i - 1];
	}
	For(i, 1, n) if (!IS[i] && !is[i]) ans[sz1[i]]++;
	For(i, 1, k) pre[i] = pre[i - 1] + sz1[a[i]];
	Dec(i, k, 1) suf[i] = suf[i + 1] + sz1[a[i]];
	For(i, 1, k) if (!is[a[i]]) ans1[i] = sz1[a[i]];
//	For(i, 1, n) cout << sz1[i] << ' ';
//	cout << '\n';
//	For(i,1, k) cout << ans1[i] << ' ';
//	cout << '\n';
//	For(i, 1, k) cout << lft[i] << ' ';
//	cout << '\n';
//	For(i, 1, k) cout << rgt[i] << ' ';
//	cout << '\n';
	int last = 0;
	memset(b, 0, sizeof(b));
	For(i, 1, k) {
		if (max(rgt[i], lft[i]) != rgt[i]) {
//			cout << i << ' ' << a[i] << ' ' << last << '\n';
			if (val[a[i]] == lft[i]) {
				if (cnt[a[i]] == 1) b[last] += sz1[son[a[i]]], b[i] -= sz1[son[a[i]]];
			} else b[last] += sz1[a[i]], b[i] -= sz1[a[i]];
		}
		if (val[a[i]] == lft[i]) last = i;
	}
	For(i, 1, k) b[i] += b[i - 1];
	For(i, 1, k) if (!is[a[i]]) ans1[i] += b[i];
//	For(i, 1, k) cout << ans1[i] << ' ';
//	cout << '\n';
	memset(b, 0, sizeof(b));
	last = k + 1;
	Dec(i, k, 1) {
		if (max(rgt[i], lft[i]) != lft[i]) {
			if (val[a[i]] == rgt[i]) {
				if (cnt[a[i]] == 1) b[i + 1] += sz1[son[a[i]]], b[last + 1] -= sz1[son[a[i]]];
			} else b[i + 1] += sz1[a[i]], b[last + 1] -= sz1[a[i]];
		}
		if (val[a[i]] == rgt[i]) last = i;
	}
	For(i, 1, k) b[i] += b[i - 1];
	For(i,1, k) if (!is[a[i]]) ans1[i] += b[i];
	For(i ,1, k) if (!is[a[i]]) ans[ans1[i]]++;
//	cout << n << ' ';
	Dec(i, n, 1) {
		if (ans[i]) {
			assert(i <= m);
			cout << i << ' ' << ans[i];
			return 0;
		}
	}
	cout << 0 << ' ' << n - m;
	return 0;
} 
