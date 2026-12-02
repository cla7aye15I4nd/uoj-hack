#include<bits/stdc++.h>
using namespace std;
const int N = 50005;
const int b1 = 131, b2 = 721, m1 = 998244353, m2 = 1000000007;
int n, rA[N], rB[N];
string s;
int pw[N], pww[N];
pair<int, int> h[N];
void init(){
	pw[0] = pww[0] = 1;
	h[0] = {0, 0};
	for (int i = 1; i <= n; i++){
		pw[i] = 1ll * pw[i - 1] * b1 % m1;
		pww[i] = 1ll * pww[i - 1] * b2 % m2;
		h[i].first = (1ll * h[i - 1].first * b1 + (int)s[i]) % m1;
		h[i].second = (1ll * h[i - 1].second * b2 + (int)s[i]) % m2;
	}
}
pair<int, int> get(int l, int r){
	return {(h[r].first - 1ll * h[l - 1].first * pw[r - l + 1] % m1 + m1) % m1, (h[r].second - 1ll * h[l - 1].second * pww[r - l + 1] % m2 + m2) % m2};
}
int lcp(int i, int j){
	int l = 0, r = n - max(i, j) + 1, ans = 0;
	while (l <= r){
		int mid = (l + r) >> 1;
		if (get(i, i + mid - 1) == get(j, j + mid - 1))
			ans = mid, l = mid + 1;
		else
			r = mid - 1;
	}
	return ans;
}
int lcs(int i, int j){
	int l = 0, r = min(i, j), ans = 0;
	while (l <= r){
		int mid = (l + r) >> 1;
		if (get(i - mid + 1, i) == get(j - mid + 1, j))
			ans = mid, l = mid + 1;
		else
			r = mid - 1;
	}
	return ans;
}
int T;
int main(){
#ifndef ONLINE_JUDGE
	clog << unitbuf;
#endif
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin >> T;
	while (T--){
		cin >> s;
		n = s.size();
		s = " " + s;
		memset(rA, 0, sizeof rA);
		memset(rB, 0, sizeof rB);
		init();
		for (int len = 1; len <= n; len++){
			for (int i = len; i + len <= n; i += len){
				int P = lcp(i, i + len), S = lcs(i - 1, i + len - 1);
				int L = max(i - S, i - len + 1);
				int R = min(i + P - len, i);
				if (L > R)
					continue;
				rB[L]++;
				rB[R + 1]--;
				rA[L + 2 * len - 1]++;
				rA[R + 2 * len]--;
			}
		}
		for (int i = 1; i <= n; i++){
			rA[i] += rA[i - 1];
			rB[i] += rB[i - 1];
		}
		long long res = 0;
		for (int i = 1; i < n; i++){
			res += 1ll * rA[i] * rB[i + 1];
		}
		cout << res << "\n";
	}
	return 0;
}
