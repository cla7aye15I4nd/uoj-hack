#include <bits/stdc++.h>
#define lep(i, a, b) for (int i = (a), ed##i = (b); i <= ed##i; ++i)
#define rep(i, a, b) for (int i = (a), ed##i = (b); i >= ed##i; --i)
#define pb push_back
#define gmx(a, b) a = std::max(a, b)
#define gmn(a, b) a = std::min(a, b)
#define vec(typ) std::vector <typ>
#define arr(typ, num) std::array<typ, num>

const int LN = 2e5 + 7;
typedef long long ll;

bool FIRPOS;

int n, m, col[LN], dep[LN], fa[LN], mxd[LN], up[LN];
int ans, cnt, sz[LN], szi[LN], nu[3], blk[LN], tmp[LN];
vec(int) lk;
vec(arr(int, 2)) e[LN];

bool ENDPOS;

int dfs(int u, int f, int l) {
	int r = 0, c; if (col[u]) r = u, mxd[u] = l; else mxd[u] = 0;
	dep[u] = l, fa[u] = f;
	for (auto [v, w] : e[u]) if (v != f) {
		up[v] = w, c = dfs(v, u, l + w), gmx(mxd[u], mxd[v]);
		if (dep[c] > dep[r]) r = c;
	} return r;
}
void init(int u, int D) {
	sz[u] = (col[u] and dep[u] == D);
	for (auto [v, w] : e[u]) if (v != fa[u]) 
		init(v, D), sz[u] += sz[v], blk[u] += blk[v];
}
void sol(int u, int fir, int sec) {
	if (!mxd[fir] or mxd[fir] == mxd[sec]) return;
	if (col[u]) ++tmp[fir];
	for (auto [v, w] : e[u]) if (v != fa[u]) sol(v, fir, sec);
}
void get(int u, int t, int vl) {
	if (!col[u]) {
		int tot = blk[u] + (sz[u] == t) * vl;
		if (tot > ans) ans = tot, cnt = 1;
		else if (tot == ans) ++cnt;
	}
	for (auto [v, w] : e[u]) if (v != fa[u]) get(v, t, vl);
}

int main() {
	std::ios::sync_with_stdio(false),
	std::cin.tie(nullptr), std::cout.tie(nullptr);
	int c1 = clock(), _x, _u, _v, _w;

	std::cin >> n >> m;
	lep(i, 1, m) std::cin >> _x, col[_x] = blk[_x] = 1;
	lep(i, 2, n) std::cin >> _u >> _v >> _w, e[_u].pb({_v, _w}), e[_v].pb({_u, _w});
	
	int _y = dfs(_x, 0, 0);
	_x = dfs(_y, 0, 0);
	
	int _r = _y, _s = 0;
	while (_x != _y) {
		if (_s * 2 >= mxd[_y]) { _r = _x; break; }
		_s += up[_x], _x = fa[_x];
	}
	dfs(_r, 0, 0);
	
	for (auto [v, w] : e[_r]) {
		init(v, mxd[v]);
		if (!mxd[v]) continue;
		if (mxd[v] >= mxd[nu[0]]) nu[2] = nu[1], nu[1] = nu[0], nu[0] = v;
		else if (mxd[v] >= mxd[nu[1]]) nu[2] = nu[1], nu[1] = v;
		else if (mxd[v] >= mxd[nu[2]]) nu[2] = v;
	}
	
	for (auto [v, w] : e[_r]) {
		if (v == nu[0]) sol(v, nu[1], nu[2]);
		else if (v == nu[1]) sol(v, nu[0], nu[2]);
		else sol(v, nu[0], nu[1]);
	}
	
	if (!col[_r]) ans = m, cnt = 1;
	else if (nu[0] and mxd[nu[0]] != mxd[nu[1]]) ++tmp[nu[0]];
	
	for (auto [v, w] : e[_r]) get(v, sz[v], tmp[v]);
	
	if (!ans) cnt = n - m;
	std::cout << ans << ' ' << cnt << '\n';
	
	std::cerr << clock() - c1 << " ms " << std::fabs(&FIRPOS - &ENDPOS) / 1024 / 1024 << " MB\n";
	return 0;
}
