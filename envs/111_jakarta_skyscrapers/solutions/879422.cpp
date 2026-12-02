#include <bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int n,m;
vector<int> e[N];
pair<int,int> s,doge[N];
queue<pair<pair<int,int>,int>> q;
bitset<N> vis[N];
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n>>m;
	for(int i=0;i<m;i++){
		cin>>doge[i].first>>doge[i].second;
		e[doge[i].first].push_back(doge[i].second);
	}
	for(int x:e[doge[0].first]){
		q.emplace(make_pair(doge[0].first,x),0);
	}
	while(!q.empty()){
		pair<pair<int,int>,int> x=q.front();
		q.pop();
		int b=x.first.first,p=x.first.second,w=x.second;
		if(b==doge[1].first){
			cout<<w<<"\n";
			return 0;
		}
		if(b-p>=0&&vis[b-p][p]==0){
			q.emplace(make_pair(b-p,p),w+1);
			if(!e[b-p].empty()&&vis[b-p][e[b-p][0]]==0){
				for(int y:e[b-p]){
					if(y==p) continue;
					vis[b-p][y]=1;
					q.emplace(make_pair(b-p,y),w+1);
				}
			}
			vis[b-p][p]=1;
		}if(b+p<n&&vis[b+p][p]==0){
			q.emplace(make_pair(b+p,p),w+1);
			if(!e[b+p].empty()&&vis[b+p][e[b+p][0]]==0){
				for(int y:e[b+p]){
					if(y==p) continue;
					vis[b+p][y]=1;
					q.emplace(make_pair(b+p,y),w+1);
				}
			}
			vis[b+p][p]=1;
		}
	}
	cout<<-1<<"\n";
	return 0;
}
