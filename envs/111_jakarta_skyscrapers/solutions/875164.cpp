#include<bits/stdc++.h>
using namespace std;

int n,m,ed,begin;
vector <int> step[30005];
bool vis[30005][175],vis2[30005];
struct Node{ int cur,stp,dis,to; };
signed main(){
//	freopen("skyscraper.in","r",stdin);
//	freopen("skyscraper.out","w",stdout);
	queue <Node> q;
	cin >> n >> m;
	for (int i = 1;i <= m;++i){
		int b,p; cin >> b >> p;
		++b; if (i == 2) ed = b; else if (i == 1){
			q.push({b,p,0,1});
			q.push({b,p,0,2});
			if (p <= 173) vis[b][p] = 1;
		}
		step[b].emplace_back(p);
	}
	while (!q.empty()){
		auto [now,stp,dis,to] = q.front(); q.pop();
		if (now == ed){ cout << dis; return 0; }
		if (!vis2[now]){
			for (auto s : step[now]){
				if (now - s >= 1){
					if (s <= 173 && !vis[now - s][s]) q.push({now - s,s,dis + 1,1}), vis[now - s][s] = 1;
					else if (s > 173) q.push({now - s,s,dis + 1,1});
				} if (now + s <= n){
					if (s <= 173 && !vis[now + s][s]) q.push({now + s,s,dis + 1,2}), vis[now + s][s] = 1;
					else if (s > 173) q.push({now + s,s,dis + 1,2});
				}
			}
			vis2[now] = 1;
		}
		int nxt = now + stp * (to == 1 ? -1 : 1);
		if (nxt >= 1 && nxt <= n){
			if (stp <= 173 && !vis[nxt][stp]) q.push({nxt,stp,dis + 1,to}), vis[nxt][stp] = 1;
			else if (stp > 173) q.push({nxt,stp,dis + 1,to});
		}
	}
	cout << -1; return 0;
}

/*
5 2
0 3
2 2

*/
