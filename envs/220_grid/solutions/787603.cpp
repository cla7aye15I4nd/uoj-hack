#include<bits/stdc++.h>
using namespace std;

int type[2500005];
void solve(){
	int n,m,c; cin>>n>>m>>c;
	map<pair<int,int>,int>mp;
	vector<pair<int,int>>p(c); for(int i=0; i<c; i++) cin>>p[i].first>>p[i].second,mp[p[i]]=i+1;
	if(1ll*n*m-c<2){
		cout<<"-1\n";
		return;
	}
	int ans=2;
	vector<int>vis(c+1);
	auto bfs=[&](int s){
		queue<int>q; q.push(s),vis[s]=1;
		map<pair<int,int>,int>mp2;
		 int id=0;
		vector<pair<int,int>>tp;
		while(!q.empty()){
			int u=q.front(); q.pop();
			auto [i,j]=p[u-1];
			for(int dx=-2; dx<=2; dx++)
				for(int dy=-2; dy<=2; dy++){
					int x=i+dx,y=j+dy;
					if(x<1||x>n||y<1||y>m) continue;
					int c=mp[{x,y}];
					if(c){if(!vis[c]) vis[c]=1,q.push(c);}
					else{
						int &d=mp2[{x,y}];
						if(!d) d=++id,tp.emplace_back(x,y),type[d]=(-2<dx&&dx<2&&-2<dy&&dy<2);
						else if(!type[d]) type[d]=(-2<dx&&dx<2&&-2<dy&&dy<2);
					}
				}
		}
		int N=id;
		vector e(N+1,vector<int>());
		auto add=[&](int u,int v){
			e[u].emplace_back(v);
		};
		for(int i=1; i<=id; i++){
			auto [x,y]=tp[i-1];
			x++;
			int I=mp2[{x,y}];
			if(I) add(I,i),add(i,I);
			x--,y++;
			I=mp2[{x,y}];
			if(I) add(I,i),add(i,I);
		}
		vector<bool>isp(N+1),vs(N+1);
		int cnt=0,flg=0;
		vector<int>dep(N+1),low(N+1);
		auto dfs=[&](auto dfs,int u,bool root)->void{
			if(!vs[u]) vs[u]=1,cnt++;
			low[u]=dep[u];
			int t=0;
			for(int v:e[u]){
				if(!dep[v]){
					dep[v]=dep[u]+1,dfs(dfs,v,false);
					low[u]=min(low[u],low[v]);
					if(low[v]>=dep[u]) t++;
				}
				else low[u]=min(low[u],dep[v]);
			}
			if((t>1&&root)||(t&&!root)&&type[u]) isp[u]=1,flg=1;
		};
		dep[1]=1;
		dfs(dfs,1,true);
		if(cnt!=N){
			ans=0;
			return;
		}
		else if(flg) ans=1;
	};
	if(n==1||m==1) ans=1;
	for(int i=1; i<=c&&ans!=0; i++) if(!vis[i]) bfs(i);
	if(1ll*n*m-c==2ll&&ans) cout<<"-1\n";
	else cout<<ans<<'\n';
	
}
int main(){
	cin.tie(nullptr)->ios::sync_with_stdio(false);
	int t; cin>>t;
	while(t--) solve();
	return 0;
}
