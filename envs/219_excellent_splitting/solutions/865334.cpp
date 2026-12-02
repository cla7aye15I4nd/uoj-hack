#include <bits/stdc++.h>

#ifdef LOCAL
#include <debug.h>
#else
#define debug(...)
#define debug_arr(...)
#define debug_endl(...)
#endif

using i64 = long long;
using u64 = unsigned long long;

template<class T>
struct SuffixArray {
	std::vector<int> sa, rk, h;

	SuffixArray() {}
	SuffixArray(const std::basic_string<T> &s) {
		init(s);
	}

	void init(const std::basic_string<T> &s) {
		int n = s.length();

		sa.resize(n);
		std::iota(sa.begin(), sa.end(), 0);
		std::ranges::sort(sa, {}, [&](int i) -> T {
			return s[i];
		});

		rk.resize(n);
		rk[sa[0]] = 0;
		for (int i = 1; i < n; i++) {
			rk[sa[i]] = rk[sa[i - 1]] + (s[sa[i]] != s[sa[i - 1]]);
		}

		for (int k = 1; rk[sa[n - 1]] != n - 1; k *= 2) {
			std::vector<int> o(k);
			std::iota(o.begin(), o.end(), n - k);
			for (int i : sa) {
				if (i >= k) {
					o.push_back(i - k);
				}
			}

			std::vector cnt(rk[sa[n - 1]] + 1, 0);
			for (int i = 0; i < n; i++) {
				cnt[rk[i]]++;
			}
			std::exclusive_scan(cnt.begin(), cnt.end(), cnt.begin(), 0);
			for (int i : o) {
				sa[cnt[rk[i]]++] = i;
			}

			std::vector<int> nrk(n);
			nrk[sa[0]] = 0;
			for (int i = 1; i < n; i++) {
				nrk[sa[i]] = nrk[sa[i - 1]] + (rk[sa[i]] != rk[sa[i - 1]] || sa[i - 1] + k == n || rk[sa[i] + k] != rk[sa[i - 1] + k]);
			}
			std::swap(rk, nrk);
		}

		h.resize(n - 1);
		for (int i = 0, j = 0; i < n; i++) {
			if (rk[i] == n - 1) {
				continue;
			}

			j -= j > 0;
			while (i + j < n && sa[rk[i] + 1] + j < n && s[i + j] == s[sa[rk[i] + 1] + j]) {
				j++;
			}
			h[rk[i]] = j;
		}
	}
};

template<class T, class Cmp = std::less<T>>
struct RMQ {
	static constexpr int B = 64;
	const Cmp cmp = {};

	int n;
	std::vector<T> a;
	std::vector<std::vector<T>> st;
	std::vector<T> pre, suf;
	std::vector<u64> stk;

	RMQ() {}
	RMQ(const std::vector<T> &val) {
		init(val);
	}

	void init(const std::vector<T> &val) {
		n = val.size();
		a = pre = suf = val;

		for (int i = 1; i < n; i++) {
			if (i % B) {
				pre[i] = std::min(pre[i], pre[i - 1], cmp);
			}
		}
		for (int i = n - 2; i >= 0; i--) {
			if (i % B != B - 1) {
				suf[i] = std::min(suf[i], suf[i + 1], cmp);
			}
		}

		int m = (n + B - 1) / B;
		st.assign(std::__lg(m) + 1, std::vector<T>(m));

		for (int i = 0; i < m; i++) {
			int l = i * B, r = std::min(l + B, n);
			st[0][i] = a[l];
			for (int j = l + 1; j < r; j++) {
				st[0][i] = std::min(st[0][i], a[j], cmp);
			}
		}
		for (int i = 1; i <= std::__lg(m); i++) {
			for (int j = 0; j + (1 << i) <= m; j++) {
				st[i][j] = std::min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))], cmp);
			}
		}

		stk.resize(n);
		for (int i = 0; i < m; i++) {
			int l = i * B, r = std::min(l + B, n);
			u64 cur = 0;
			for (int j = l; j < r; j++) {
				while (cur && cmp(a[j], a[l + std::__lg(cur)])) {
					cur ^= 1ull << std::__lg(cur);
				}
				cur |= 1ull << (j - l);
				stk[j] = cur;
			}
		}
	}

	T operator()(int l, int r) {
		if (l / B != (r - 1) / B) {
			T res = std::min(suf[l], pre[r - 1], cmp);
			int s = l / B + 1, t = r / B;
			if (s < t) {
				int i = std::__lg(t - s);
				res = std::min({res, st[i][s], st[i][t - (1 << i)]}, cmp);
			}
			return res;
		} else {
			int i = l / B * B;
			return a[l + std::countr_zero(stk[r - 1] >> (l - i))];
		}
	}
};

void solve() {
	std::string s;
	std::cin >> s;

	int n = s.length();
	std::array sa = {SuffixArray(s), SuffixArray(std::string(s.rbegin(), s.rend()))};
	std::array rmq = {RMQ(sa[0].h), RMQ(sa[1].h)};

	auto lcp = [&](int i, int j) -> int {
		i = sa[0].rk[i], j = sa[0].rk[j];
		if (i > j) {
			std::swap(i, j);
		}

		return rmq[0](i, j);
	};
	auto lcs = [&](int i, int j) -> int {
		i = sa[1].rk[n - i - 1], j = sa[1].rk[n - j - 1];
		if (i > j) {
			std::swap(i, j);
		}

		return rmq[1](i, j);
	};

	std::vector f(n + 1, 0), g(n + 1, 0);
	for (int i = 1; i < n; i++) {
		for (int j = 0; j < n - i; j += i) {
			int l = j - std::min(lcs(j, j + i), i) + 1, r = j + std::min(lcp(j, j + i), i) + 1 - i;
			if (l < r) {
				f[l]++, f[r]--;
				g[l + 2 * i - 1]++, g[r + 2 * i - 1]--;
			}
		}
	}
	for (int i = 0; i < n; i++) {
		f[i + 1] += f[i];
		g[i + 1] += g[i];
	}

	i64 ans = 0;
	for (int i = 1; i < n; i++) {
		ans += 1ll * g[i - 1] * f[i];
	}

	std::cout << ans << "\n";
}

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout.setf(std::ios::fixed);
	std::cout.precision(10);

	int t;
	std::cin >> t;

	while (t--) {
		solve();
		debug_endl(std::endl);
	}

	return 0;
}
