#include <bits/stdc++.h>
#define ll long long
using namespace std;
int t,n,m,c,x[100005],ds[2500005],f[100005],val[100005],mx[8]={-1,-1,-1,0,0,1,1,1},my[8]={-1,0,1,-1,1,-1,0,1},
nx[4]={-1,1,0,0},ny[4]={0,0,1,-1},y[100005],dfn[2500000],low[2500000],cnt,tot,px[2500000],py[2500000];
unordered_map<ll,int> id,vis;
bitset<2500000> ok;
vector<int> g[2500000];
ll I(int i,int j){
	return 1ll*i*m+j;
}
int find(int x){
	return f[x]^x?f[x]=find(f[x]):x;
}
void dfs(int x,int c){
	if(ds[x]) return ;
	ds[x]=c;
	for(int y:g[x])
		dfs(y,c);
}
void dfs2(int x,int fa,bool &flg){
	if(flg) return ;
	dfn[x]=low[x]=++cnt;
	int son=0;
	for(int y:g[x])
		if(!dfn[y])
			dfs2(y,x,flg),low[x]=min(low[x],low[y]),son+=(low[y]>=dfn[x]);
		else low[x]=min(low[x],dfn[y]);
	if(son>(!fa)&&ok[x]) flg=1;
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>t;
	while(t--){
		cin>>n>>m>>c;
		tot=0;
		id.clear(),vis.clear();
		for(int i=1;i<=c;i++) cin>>x[i]>>y[i],vis[I(x[i],y[i])]=i,f[i]=i,val[i]=0;
		if(!c){
			if(1ll*n*m<=2) cout<<"-1\n"; 
			else if(n==1||m==1) cout<<"1\n";
			else cout<<"2\n";
			continue;
		} 
		for(int i=1;i<=c;i++)
			for(int j=max(x[i]-1-(x[i]+2>n||y[i]+2>m||y[i]-2<1),1);j<=min(x[i]+2,n);j++)
				for(int k=max(y[i]-2,1);k<=min(y[i]+2,m);k++)
					if(!vis.count(I(j,k))&&!id.count(I(j,k)))
						id[I(j,k)]=++tot,px[tot]=j,py[tot]=k,ok[tot]=(abs(x[i]-j)<=1&&abs(y[i]-k)<=1);
					else if(abs(x[i]-j)<=1&&abs(y[i]-k)<=1&&!vis.count(I(j,k)))
						ok[id[I(j,k)]]=1;
		for(int i=1;i<=tot;i++) g[i].clear(),ds[i]=dfn[i]=0;
		for(int i=1;i<=tot;i++)
			for(int j=0;j<4;j++){
				int dx=px[i]+nx[j],dy=py[i]+ny[j];
				if(dy&&dy<=m&&id.count(I(dx,dy))) g[i].push_back(id[I(dx,dy)]);
			}
		bool flg=0;
		for(int i=1,c=0;i<=tot;i++)
			if(!ds[i])
				dfs(i,++c);
		for(int i=1;i<=c;i++)
			for(int j=0;j<8;j++){
				int dx=x[i]+mx[j],dy=y[i]+my[j];
				if(dy&&dy<=m&&vis.count(I(dx,dy))) f[find(i)]=find(vis[I(dx,dy)]);
			}
		for(int i=1;!flg&&i<=c;i++){
			int &now=val[find(i)];
			for(int j=max(x[i]-1,1);!flg&&j<=min(x[i]+1,n);j++)
				for(int k=max(y[i]-1,1);k<=min(y[i]+1,m);k++)
					if(id.count(I(j,k))){
						int r=ds[id[I(j,k)]];
						if(!now) now=r;
						if(now^r){
							flg=1;
							break;
						} 
					}
		}
		
		if(flg){
			cout<<"0\n";
			continue;
		}
		if(1ll*n*m-c<=2){
			cout<<"-1\n";
			continue;
		}
		if(n==1||m==1){
			cout<<"1\n";
			continue;
		}
		for(int i=1;i<=tot;i++)
			if(!dfn[i])
				dfs2(i,0,flg);
		cout<<(flg?"1\n":"2\n");
	}
	return 0;
}
