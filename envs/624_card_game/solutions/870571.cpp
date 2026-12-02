#include <bits/stdc++.h>
#define ll long long
#define Fast_IO ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

using namespace std;

const int KmaxN = 1e6 + 5;

int ans = 1e9;
int n, m;
//bool vis1[KmaxN], vis2[KmaxN];
bool vis[KmaxN];
int cnt1[KmaxN << 1], cnt2[KmaxN << 1];

struct node {
	int a, pos, op;
	bool operator < (const node &other) const {
		return a < other.a;
	}
} p[KmaxN << 1];

int main() {
	Fast_IO;
	cin >> n >> m;
	for (int i = 1, x; i <= n; i++) {
		cin >> x;
		p[i] = {x, i, 1};
	}
	for (int i = n+1, x; i <= n * 2; i++) {
		cin >> x;
		p[i] = {x, i - n, 0};
	}
	sort(p + 1, p + n * 2 + 1);
	
	int l = 0, r = n * 2 + 1, sum = 0;
	for (; !vis[p[l + 1].pos] && sum + p[l + 1].op <= m;) {
		l++;
		vis[p[l].pos] = true;
		sum += p[l].op;
	}
	for (; !vis[p[r - 1].pos] && sum + p[r - 1].op <= m;) {
		r--;
		vis[p[r].pos] = true;
		sum += p[r].op;
	}
	
	for (; l >= 0;) {
		ans = min(ans, p[r - 1].a - p[l + 1].a);
		vis[p[l].pos] = false;
		sum -= p[l].op;
		l--;
		for (; !vis[p[r - 1].pos] && sum + p[r - 1].op <= m; ) {
			r--;
			vis[p[r].pos] = true;
			sum += p[r].op;
		}
	}
	cout << ans << '\n';
	return 0;
}
