// Hydro submission #6a7da4759d210c575c8edd0b@1786618997515
#include<bits/stdc++.h>
using namespace std;
const int N = 1e6 + 6;
int fa[N];
inline int find(int x){
	if(x == fa[x]) return x;
	return fa[x] = find(fa[x]);
}
struct Node{
	int x, y, e;
	bool operator < (const Node &rhs) const {
		return e > rhs.e;
	}
} a[N];
int p[N], k;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin >> T;
	while(T--){
		int n;
		cin >> n;
		k = 0;
		bool flag = 1;
		for(int i = 1; i <= n; i++){
			cin >> a[i].x >> a[i].y >> a[i].e;
			p[++k] = a[i].x;
			p[++k] = a[i].y;
		}
		sort(p + 1, p + k + 1);
		for(int i = 1; i <= n; i++){
			a[i].x = lower_bound(p + 1, p + k + 1, a[i].x) - p - 1;
			a[i].y = lower_bound(p + 1, p + k + 1, a[i].y) - p - 1;
			fa[a[i].x] = a[i].x;
			fa[a[i].y] = a[i].y;
		}
		sort(a + 1, a + n + 1);
		for(int i = 1; i <= n; i++){
			int fx = find(a[i].x), fy = find(a[i].y);
			if(a[i].e){
				if(fx ^ fy) fa[fx] = fy;
			}else if(fx == fy){
				flag = 0;
				break;
			}
		}
		if(flag) cout << "YES\n";
		else cout << "NO\n";
	}
	return 0;
}
