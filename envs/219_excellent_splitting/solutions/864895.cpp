#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 3e4 + 10, M = 18;

char s[N];
int n;
int a[N], b[N];

struct sa {
int sa[N * 2], rk[N * 2], id[N], rk2[N], cnt[N], h[N];
int f[N][M], lg[N];
// bool flag = false;

void SA() {
//	flag = ok;
    int m = 127, p;
    for (int i = 0 ; i <= m ; i++) cnt[i] = 0;
    for (int i = 1 ; i <= n ; i++) rk[i] = s[i], ++cnt[s[i]];
    for (int i = 1 ; i <= m ; i++) cnt[i] += cnt[i - 1];
    for (int i = n ; i >= 1 ; i--) sa[cnt[rk[i]]--] = i;
    for (int w = 1 ; ; w <<= 1, m = p) {
        int cur = 0;
        for (int i = n - w + 1 ; i <= n ; i++) id[++cur] = i;
        for (int i = 1 ; i <= n ; i++)
            if (sa[i] > w) id[++cur] = sa[i] - w;
        
        for (int i = 0 ; i <= m ; i++) cnt[i] = 0;
        for (int i = 1 ; i <= n ; i++) ++cnt[rk[i]];
        for (int i = 1 ; i <= m ; i++) cnt[i] += cnt[i - 1];
        for (int i = n ; i >= 1 ; i--) sa[cnt[rk[id[i]]]--] = id[i];
        
        p = 0;
        for (int i = 1 ; i <= n ; i++) rk2[i] = rk[i];
        for (int i = 1 ; i <= n ; i++)
            if (rk2[sa[i]] == rk2[sa[i - 1]] && rk2[sa[i] + w] == rk2[sa[i - 1] + w])
                rk[sa[i]] = p;
            else rk[sa[i]] = ++p;
        if (p == n) break;
    }
    for (int i = 1 ; i <= n ; i++) rk2[i] = 0;
}

void height() {
	for (int i = 1 ; i <= n + 1 ; i++) h[i] = 0;
    for (int i = 1, k = 0 ; i <= n ; i++) {
//		if (rk[i] <= 1) continue;
        if (k) --k;
        while (i + k <= n && sa[rk[i] - 1] + k <= n && s[i + k] == s[sa[rk[i] - 1] + k]) ++k;
        h[rk[i]] = k;
    }
}

void ST() {
	for (int i = 1 ; i <= n ; i++) f[i][0] = h[i];
	for (int j = 1 ; j < M ; j++)
		for (int i = 1 ; i <= n ; i++) {
			f[i][j] = f[i][j - 1];
			if (i + (1 << (j - 1)) <= n)
				f[i][j] = min(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
		}
	for (int i = 0, j = 1 ; j <= n ; i++, j <<= 1)
		for (int k = j ; k < j * 2 && k <= n ; k++) lg[k] = i;
}

int lcp(int l, int r) {		// lcp(sa[l], sa[r])
	if (l > n || r > n) return 0;
	l = rk[l], r = rk[r];
//	if (flag) l = n - l + 1, r = n - r + 1;
	if (l == r) return n - sa[l] + 1;
	if (l > r) swap(l, r);
	++l;
	int t = lg[r - l];
	return min(f[l][t], f[r - (1 << t) + 1][t]);
}
} c[2];	// 0 suf | 1 pre

int main() {
	int T;
	scanf("%d", &T);
	for ( ; T-- ; ) {
		scanf("%s", s + 1);
	    n = strlen(s + 1);
	    for (int i = 0 ; i <= n ; i++) a[i] = b[i] = 0;
	    c[0].SA();
	    c[0].height();
	    c[0].ST();
	    reverse(s + 1, s + n + 1);
	    c[1].SA();
	    c[1].height();
	    c[1].ST();
	    reverse(s + 1, s + n + 1);
//	    while (true) {int l, r; cin >> l >> r; cout << c[1].lcp(l, r) << endl;}
		for (int len = 1 ; len <= n / 2 ; len++)
			for (int j = 1 ; j < n / len ; j++) {
				int x = j * len, y = (j + 1) * len;
				int u = c[1].lcp(n - x + 2, n - y + 2), v = c[0].lcp(x, y);
				u = min(u, len - 1);
				v = min(v, len);
				if (u + v >= len) {
					int w = u + v - len;
					b[x - u]++, b[x - u + w + 1]--;
					a[y + v - w - 1]++, a[y + v]--;
				}
			}
//		for (int i = 1 ; i <= n ; i++) cout << c[0].h[i] << " "; puts("");
//		for (int i = 1 ; i <= n ; i++) cout << c[1].h[i] << " "; puts("");
//		for (int i = 1 ; i <= n ; i++) cout << a[i] << " " << b[i] << endl; 
		for (int i = 1 ; i <= n ; i++) a[i] += a[i - 1], b[i] += b[i - 1];
		ll ans = 0;
		for (int i = 1 ; i < n ; i++)
			ans += 1LL * a[i] * b[i + 1];
		printf("%lld\n", ans);
	}
	return 0;
}
