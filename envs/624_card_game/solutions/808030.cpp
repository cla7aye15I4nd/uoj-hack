#include<bits/stdc++.h>
using namespace std;
int n, m;
struct crd{
	int f, b, id;
}a[1000005], ta[1000005];
int st[21][1000005], stm[21][1000005];
void iniST(){
	for (int i = 1; i <= n; i++)
		st[0][i] = a[i].b;
	for (int j = 1; j <= 20; j++)
		for (int i = 1; i + (1 << j) - 1 <= n; i++)
			st[j][i] = max(st[j - 1][i], st[j - 1][i + (1 << j - 1)]);
	for (int i = 1; i <= n; i++)
		stm[0][i] = a[i].b;
	for (int j = 1; j <= 20; j++)
		for (int i = 1; i + (1 << j) - 1 <= n; i++)
			stm[j][i] = min(stm[j - 1][i], stm[j - 1][i + (1 << j - 1)]);
}
inline int qmx(int l, int r){
	if (l > r)
		return INT_MIN;
	int len = __lg(r - l + 1);
	return max(st[len][l], st[len][r - (1 << len) + 1]);
}
inline int qmn(int l, int r){
	if (l > r)
		return INT_MAX;
	int len = __lg(r - l + 1);
	return min(stm[len][l], stm[len][r - (1 << len) + 1]);
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; i++)
		cin >> a[i].f;
	for (int i = 1; i <= n; i++)
		cin >> a[i].b;
	sort(a + 1, a + 1 + n, [](crd u, crd v){return u.f < v.f;});
	for (int i = 1; i <= n; i++){
		ta[i] = a[i];
		ta[i].id = i;
	}
	sort(ta + 1, ta + 1 + n, [](crd u, crd v){return u.b < v.b;});
	iniST();
	int l = 0, r = 1e9, ans;
	while (l <= r){
		int mid = (l + r) >> 1;
		int pos = 0;
		bool fnd = 0;
	//	cout << mid << "\n";
		for (int i = 1; i <= n; i++){
			while (pos < n && a[pos + 1].f <= a[i].f + mid)
				++pos;
			if (qmx(pos + 1, n) > a[i].f + mid || qmn(pos + 1, n) < a[i].f)
				continue;
			if (qmx(1, i - 1) > a[i].f + mid || qmn(1, i - 1) < a[i].f)
				continue;
			if ((n - pos) + (i - 1) > m)
				continue;
	//		cout << mid << " " << i << " " << pos << "\n";
			fnd = 1;
			break;
		}
	//	cout << fnd << "\n";
		int p1 = 0, p2 = 0;
		for (int i = 1; i <= n; i++){
			while (p1 < n && a[p1 + 1].f < ta[i].b)
				++p1;
			while (p2 < n && a[p2 + 1].f <= ta[i].b + mid)
				++p2;
		//	cout << ta[i].b << " " << p1 << " " << p2 << "\n";
			if (qmx(p2 + 1, n) > ta[i].b + mid || qmn(p2 + 1, n) < ta[i].b)
				continue;
			if (qmx(1, p1) > ta[i].b + mid || qmn(1, p1) < ta[i].b)
				continue;
			if ((n - p2) + p1 + (p1 < ta[i].id && ta[i].id <= p2) > m)
				continue;
		//	cout << mid << " " << i << " " << p1 << " " << p2 << "\n";
			fnd = 1;
			break;
		}
	//	cout << fnd << "\n";
		if (fnd)
			ans = mid, r = mid - 1;
		else
			l = mid + 1;
	}
	cout << ans;
	return 0;
}

