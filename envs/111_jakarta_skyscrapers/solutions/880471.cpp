#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 30010;
const int inf = 1e9;
const int hs = 131;// 或 1331
//unsigned long long 
//cout << fixed << setprecision(3)
//cout << setw(5) << 
//continue
bitset<maxn * maxn> vis;
vector<int> v[maxn];
struct S1{
	int x, w, nw;
	// bool operator < (const S1 & a) const{
		// return w > a.w;
	// }
};
deque<S1> q;
signed main(){
    //freopen("a.in", "r", stdin);
    //freopen("a.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m, lt = 0, st = 0;
    cin >> n >> m;
    for(int i = 1;i <= m;i++){
    	int x, p;
    	cin >> x >> p;
    	if(i == 1) st = x;
    	if(i == 2) lt = x;
    	// if(vis[p * n + x]) continue;
    	// vis[p * n + x] = 1;
    	v[x].push_back(p);
    	// cout << x << endl;
    }
    // vis.reset();
    if(lt == st){
    	cout << 0;
    	return 0;
    }
    q.push_back({st, 0, 0});
    vis[st] = 1;
    while(!q.empty()){
    	int id = q.front().x;
    	int nw = q.front().nw;
    	int w = q.front().w;
    	q.pop_front();
    	// if(vis[nw * n + id]) continue;
    	// cout << id << ' ' << w << ' ' << nw << endl;
    	vis[nw * n + id] = 1;
    	for(int i : v[id]){
    		int to = id;
			if(vis[i * n + to]) continue;
			vis[i * n + to] = 1;
			q.push_front({to, w, i});
    	}
    	v[id].clear();
		int to = id - nw;
    	// cout << id << "-" << to << endl;
		if(to < n && to >= 0){
			if(!vis[nw * n + to]){
    			if(to == lt){
    				cout << w + 1;
    				return 0;
    			}
    			// vis[nw * n + to] = 1;
    			q.push_back({to, w + 1, nw});
			} 
		}
		to = id + nw;
		// cout << to << endl;
		if(to < n && to >= 0){
			if(!vis[nw * n + to]){
    			if(to == lt){
    				cout << w + 1;
    				return 0;
    			}
    			// vis[nw * n + to] = 1;
				q.push_back({to, w + 1, nw});
			}
		}
    }
    cout << -1;
    return 0;
}

