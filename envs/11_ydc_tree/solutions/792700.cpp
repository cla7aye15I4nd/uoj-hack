#include<bits/stdc++.h>
#define N 100009
#define pii pair<int,int>
#define fi first
#define se second
#define mp make_pair
#define INF 0x3f3f3f3f
using namespace std;
pii f[N],h[N];
basic_string<pii> g[N];
int c[N],n,m;
int anc[N][20],dep[N];
bool is[N];
pii merge(pii x,pii y,int t){
	if(x.fi!=y.fi)return max(x,y);
	else return mp(x.fi,t);
}
pii operator+(const pii x,const int y){
	return mp(x.fi+y,x.se);
}
void dfs1(int u,int fa){
	anc[u][0]=fa;for(int i=1;i<=__lg(n);i++)anc[u][i]=anc[anc[u][i-1]][i-1];
	dep[u]=dep[fa]+1;
	for(pii v:g[u]){
		if(v.fi==fa)continue;
		dfs1(v.fi,u);
		f[u]=merge(f[u],f[v.fi]+v.se,u);
	}
}
pii pre[N],suf[N];
void dfs2(int u,int fa){
	pre[0]=suf[g[u].size()]=mp(-INF,u);
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i].fi;
		if(v==fa)pre[i+1]=pre[i];
		else pre[i+1]=merge(pre[i],f[v]+g[u][i].se,u);
	}
	for(int i=g[u].size()-1;~i;--i){
		int v=g[u][i].fi;
		if(v==fa)suf[i]=suf[i+1];
		else suf[i]=merge(suf[i+1],f[v]+g[u][i].se,u);
	}
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i].fi;
		if(v==fa)continue;
		h[v]=merge(h[v],merge(h[u],merge(pre[i],suf[i+1],u),u)+g[u][i].se,v);
		
	}
	for(pii v:g[u]){
		if(v.fi==fa)continue;
		dfs2(v.fi,u);
	}
}
void dfs3(int u,int fa){
	for(pii v:g[u]){
		if(v.fi==fa)continue;
		dfs3(v.fi,u);c[u]+=c[v.fi];
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	while(dep[x]>dep[y])x=anc[x][__lg(dep[x]-dep[y])];
	if(x==y)return x;
	for(int i=__lg(n);~i;--i)if(anc[x][i]!=anc[y][i])x=anc[x][i],y=anc[y][i];
	return anc[x][0];
}
int main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	cin>>n>>m;for(int i=1;i<=n;i++)f[i]=h[i]=mp(-INF,i);
	for(int i=1,x;i<=m;i++)cin>>x,f[x]=h[x]=mp(0,x),is[x]=1;
	for(int i=1,x,y,z;i<n;i++)cin>>x>>y>>z,g[x]+=mp(y,z),g[y]+=mp(x,z);
	dfs1(1,0);dfs2(1,0);
	for(int i=1;i<=n;i++){
		f[i]=merge(f[i],h[i],i);
		if(!is[i])continue;
		c[i]++;c[f[i].se]++;
		int t=lca(i,f[i].se);
		c[t]--;c[anc[t][0]]--;
	}
	dfs3(1,0);
	int mx=-1,cnt=0;
	for(int i=1;i<=n;i++){
		if(!is[i]){
			if(mx<c[i])mx=c[i],cnt=1;
			else if(mx==c[i])++cnt;
		}
	}
	cout<<mx<<" "<<cnt<<"\n";
	return 0;
}
