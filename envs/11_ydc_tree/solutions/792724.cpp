#include<bits/stdc++.h>
using namespace std;

#define int long long
const int M=1e5+5,K=18;
int n,m,p[M];
bitset<M>col;
vector<pair<int,int>>g[M];
namespace pts50{
	const int N=1005;
	int tot,sm[N][N],all[N],dep[N][N],mx[N];
	inline void dfs(int x,int fa,int rt){
		if(col[x]&&dep[rt][x]>mx[rt])
			mx[rt]=dep[rt][x];
		for(auto [y,w]:g[x])
			if(y!=fa)dep[rt][y]=dep[rt][x]+w,dfs(y,x,rt);
	}
	inline void dfs2(int x,int fa,int rt){
		for(auto [y,w]:g[x])
			if(y!=fa)dfs2(y,x,rt),sm[rt][x]+=sm[rt][y];
	}
	inline void main(){
		int ans=0,res=0;
		for(int i=1;i<=m;++i){
			tot=0,dfs(p[i],0,i);
			for(int j=1;j<=m;++j)
				if(dep[i][p[j]]==mx[i])
					sm[i][p[j]]=1,all[i]++;

			dfs2(p[i],0,i);
		}
		for(int i=1;i<=n;++i){
			if(col[i])continue;
			int now=0;
			for(int j=1;j<=m;++j)
				if(sm[j][i]==all[j])now++;
			if(now>ans)ans=now,res=1;
			else if(now==ans)res++;
		} printf("%lld %lld",ans,res);
	}
}
namespace pts100{
	bitset<M>vis;
	int st,ed,mx,cnt,mxdis;
	int L[M],R[M],ans[M],d[M],sm[M],dis[M],dep[2][M],f[M],a[M];
	inline void dfs1(int x,int fa,bool op){
		if(col[x]&&dep[op][x]>dep[op][mx])mx=x;
		for(auto [y,w]:g[x]){
			if(y==fa)continue;
			dep[op][y]=dep[op][x]+w,
			f[y]=x,dfs1(y,x,op);
		}
	}
	inline void dfs2(int x,int fa){
		sm[x]=col[x];
		if(col[x]&&dis[x]>mxdis)mxdis=dis[x];
		for(auto [y,w]:g[x]){
			if(y==fa||vis[y])continue;
			dis[y]=dis[x]+w;
			dfs2(y,x),sm[x]+=sm[y];
		}
	}
	inline void main(){
		dfs1(1,0,0),st=mx,
		dep[1][st]=0,dfs1(st,0,1),ed=mx;
		while(mx!=st)
			a[++cnt]=mx,vis[mx]=1,mx=f[mx];
		vis[st]=1,a[++cnt]=st;
		dep[0][ed]=0,dfs1(ed,0,0);

		for(int i=1;i<=cnt;++i)
			mxdis=0,dfs2(a[i],0),d[i]=mxdis;

		for(int i=1;i<=cnt;++i){
			if(d[i]<dep[1][a[i]])
				L[i]=L[i-1]+(dep[1][a[i]]>dep[0][a[i]]?sm[a[i]]:0);
		}
		for(int i=cnt;i>=1;--i)
			if(d[i]<dep[0][a[i]])
				R[i]=R[i+1]+(dep[0][a[i]]>dep[1][a[i]]?sm[a[i]]:0);

		int res=0,tot=0;
		for(int i=1;i<=cnt;++i)
			ans[a[i]]=L[i-1]+R[i+1];
		for(int i=1;i<=n;++i){
			if(col[i])continue;
			int now=ans[i]+sm[i];
			if(now>res)res=now,tot=1;
			else if(now==res)tot++;
		}
		printf("%lld %lld",res,tot);
	}
}
signed main(){
	scanf("%lld%lld",&n,&m);
	for(int i=1;i<=m;++i)
		scanf("%lld",p+i),
		col[p[i]]=1;

	for(int i=1,u,v,w;i<n;++i)
		scanf("%lld%lld%lld",&u,&v,&w),
		g[u].emplace_back(v,w),
		g[v].emplace_back(u,w);

	if(n<=1000)pts50::main();
	else pts100::main();
	return 0;
}
