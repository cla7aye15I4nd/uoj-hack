#include <bits/stdc++.h>

#ifdef LOCAL
#include <debug.h>
#else
#define debug(...)
#define debug_arr(...)
#define debug_endl(...)
#endif

template<class F>
struct y_combinator {
	F f;

	y_combinator(F &&f): f(std::forward<F>(f)) {}

	template<class ...Args>
	decltype(auto) operator()(Args &&...args) {
		return f(std::ref(*this), std::forward<Args>(args)...);
	}
};

template<class F>
y_combinator(F) -> y_combinator<F>;

struct SCC : public std::vector<std::vector<int>> {
	SCC() {}
	SCC(int n): std::vector<std::vector<int>>(n) {}

	void add_edge(int u, int v) {
		(*this)[u].push_back(v);
	}

	std::pair<int, std::vector<int>> work() {
		int n = this->size();
		std::vector dfn(n, -1);
		std::vector<int> stk;
		stk.reserve(n);
		std::vector bel(n, -1);
		int cnt = 0;

		for (int i = 0; i < n; i++) {
			if (~dfn[i]) {
				continue;
			}

			y_combinator([&](auto &&self, int u) -> int {
				int low = dfn[u] = stk.size();
				stk.push_back(u);

				for (int v : (*this)[u]) {
					if (dfn[v] == -1) {
						low = std::min(low, self(v));
					} else if (bel[v] == -1) {
						low = std::min(low, dfn[v]);
					}
				}

				if (low == dfn[u]) {
					int v;
					do {
						v = stk.back();
						stk.pop_back();

						bel[v] = cnt;
					} while (v != u);
					cnt++;
				}

				return low;
			})(i);
		}

		return {cnt, bel};
	}
};

struct TwoSat {
	int n;
	SCC g;

	TwoSat(int n): n(n), g(2 * n) {}

	void add_clause(int i, bool x) {
		g.add_edge(i << 1 | !x, i << 1 | x);
	}
	void add_clause(int i, bool x, int j, bool y) {
		g.add_edge(i << 1 | !x, j << 1 | y);
		g.add_edge(j << 1 | !y, i << 1 | x);
	}

	std::optional<std::vector<bool>> work() {
		auto [cnt, bel] = g.work();
		if (std::ranges::any_of(std::views::iota(0, n), [&](int i) -> bool {
			return bel[i << 1 | true] == bel[i << 1 | false];
		})) {
			return std::nullopt;
		}

		std::vector<bool> res(n);
		for (int i = 0; i < n; i++) {
			res[i] = bel[i << 1 | true] < bel[i << 1 | false];
		}
		return res;
	}
};

void solve() {
	int n, d;
	std::cin >> n >> d;

	std::string s;
	std::cin >> s;

	int m;
	std::cin >> m;

	std::vector<int> u(m), v(m);
	std::vector<char> x(m), y(m);

	for (int i = 0; i < m; i++) {
		std::cin >> u[i] >> x[i] >> v[i] >> y[i];
		u[i]--, v[i]--;
	}

	std::vector<int> pos;
	for (int i = 0; i < n; i++) {
		if (s[i] == 'x') {
			pos.push_back(i);
		}
	}

	std::vector p3((d + 1) / 2 + 1, 1);
	for (int i = 0; i < (d + 1) / 2; i++) {
		p3[i + 1] = 3 * p3[i];
	}

	for (int t = 0; t < p3[(d + 1) / 2]; t++) {
		for (int i = 0; i < d; i++) {
			s[pos[i]] = 'a' + t / p3[i / 2] % 3;
		}

		TwoSat ts(n);
		for (int i = 0; i < m; i++) {
			if (std::toupper(s[u[i]]) == x[i]) {
				continue;
			}

			if (std::toupper(s[v[i]]) == y[i]) {
				ts.add_clause(u[i], !(x[i] - 'A' - (x[i] > std::toupper(s[u[i]]))));
			} else {
				ts.add_clause(u[i], !(x[i] - 'A' - (x[i] > std::toupper(s[u[i]]))), v[i], y[i] - 'A' - (y[i] > std::toupper(s[v[i]])));
			}
		}

		auto res = ts.work();
		if (res) {
			for (int i = 0; i < n; i++) {
				char c = 'A' + (*res)[i];
				c += c >= std::toupper(s[i]);

				std::cout << c;
			}
			std::cout << "\n";
			return;
		}
	}
	std::cout << -1 << "\n";
}

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.setf(std::ios::fixed);
	std::cout.precision(10);

	solve();

	return 0;
}
