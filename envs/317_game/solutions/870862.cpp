#include <bits/stdc++.h>

using namespace std;

constexpr int N = 5e4;
constexpr int M = 1e5;
mt19937_64 mrand(random_device{}());

int n, d, m;
string s;
array<int, 4> lim[M + 1];
vector<int> edge[N * 2 + 1];
int cnt, dfn[N * 2 + 1], low[N * 2 + 1], bel[N * 2 + 1];
bool ins[N * 2 + 1];
stack<int> stk;
vector<vector<int>> scc;
int col[N + 1];

int val(int id, char ch, bool rev = false) {
	int add = 0;
	char from = s[id];
	if (from == 'A' && ch == 'B' || from == 'B' && ch == 'C' || from == 'C' && ch == 'A')
		add = 1;
	if (rev)
		add ^= 1;
	return id + add * n;
}

inline void Tarjan(int node) {
	dfn[node] = low[node] = ++cnt;
	stk.push(node);
	ins[node] = true;
	for (int i : edge[node]) {
		if (dfn[i] == -1) {
			Tarjan(i);
			low[node] = min(low[node], low[i]);
		} else if (ins[i])
			low[node] = min(low[node], dfn[i]);
	}
	if (low[node] == dfn[node]) {
		scc.push_back(vector<int>{});
		while (!stk.empty()) {
			int tp = stk.top();
			stk.pop();
			ins[tp] = false;
			scc.back().push_back(tp);
			bel[tp] = scc.size();
			if (tp == node)
				break;
		}
	}
}

inline void solve() {
	for (int i = 1; i <= n * 2; i++)
		edge[i].clear();
	for (int i = 1; i <= m; i++) {
		auto [u, hu, v, hv] = lim[i];
		if (s[u] == hu)
			continue;
		if (s[v] == hv) {
			hv = int('A') + int('B') + int('C') - s[u] - hu;
			v = u;
		}
		edge[val(u, hu)].push_back(val(v, hv));
		edge[val(v, hv, true)].push_back(val(u, hu, true));
	}
	for (int i = 1; i <= n * 2; i++) {
		dfn[i] = low[i] = -1;
		ins[i] = false;
	}
	while (!stk.empty())
		stk.pop();
	scc.clear();
	cnt = 0;
	for (int i = 1; i <= n * 2; i++)
		if (dfn[i] == -1)
			Tarjan(i);
	for (int i = 1; i <= n; i++) {
		if (bel[i] == bel[i + n])
			return;
		col[i] = -1;
	}
	for (auto i : scc) {
		for (int j : i) {
			bool flag = false;
			int id = j;
			if (j > n) {
				id -= n;
				flag = true;
			}
			if (col[id] == -1)
				col[id] = flag;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (col[i] == 1) {
			if (s[i] == 'A')
				cout << 'B';
			else if (s[i] == 'B')
				cout << 'C';
			else
				cout << 'A';
		} else {
			if (s[i] == 'A')
				cout << 'C';
			else if (s[i] == 'B')
				cout << 'A';
			else
				cout << 'B';
		}
	}
	cout << '\n';
	exit(0);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n >> d >> s >> m;
	s = " " + s;
	for (int i = 1; i <= m; i++)
		for (int j = 0; j < 4; j++) {
			if (j & 1) {
				char tmp;
				cin >> tmp;
				lim[i][j] = tmp;
			} else
				cin >> lim[i][j];
		}
	vector<int> idx;
	for (int i = 1; i <= n; i++) {
		if (s[i] == 'x')
			idx.push_back(i);
		else
			s[i] = s[i] - 'a' + int('A');
	}
	while (clock() / CLOCKS_PER_SEC <= 0.9) {
		for (int i : idx)
			s[i] = 'A' + mrand() % 3;
		solve();
	}
	cout << -1 << '\n';
	return 0;
}
//
