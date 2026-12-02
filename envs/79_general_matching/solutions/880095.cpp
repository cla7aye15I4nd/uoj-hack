#include <bits/stdc++.h>
#define fo(i,l,r) for(int i(l); i<=(r); ++i)
#define fu(i,l,r) for(int i(l); i<(r); ++i)
#define fd(i,l,r) for(int i(l); i>=(r); --i)
#define popc __builtin_popcount
#define pb push_back
#define il inline
#define sz(x) (int((x).size()))
using namespace std;
const int N=505;
int n,m,x[N*N],y[N*N];
vector<int> e[N];
int p[N],dep[N],fa[N],d[N];
int c1[N],c2[N];
int pa[N];
int bz[N],tag;
int find(int u) {
	return pa[u]<0?u:pa[u]=find(pa[u]);
}
il void mc(int u,int v) {
	p[u]=v,p[v]=u;
}
il void aug(int u,int v) {
	if(u==v) return ;
	if(d[u]==0) {
		if(fa[u]==v) return ;
		return mc(fa[u],fa[fa[u]]),aug(fa[fa[u]],v),void();
	}
	mc(c1[u],c2[u]);
	aug(c1[u],u);
	aug(c2[u],v);
}
il int lca(int u,int v) {
	u=find(u),v=find(v);
	while(u!=v) {
		if(dep[u]>dep[v]) swap(u,v);
		v=find(fa[v]);
	}
	return u;
}
bool bfs(int s) {
	static int que[N];
	int *l=que,*r=que;
	++tag;
	dep[s]=d[s]=0,fa[s]=-1,bz[s]=tag,pa[s]=-1;
	*r++=s;
	for(; l!=r; ++l) {
		int u=*l;
		for(auto v : e[u]) {
			if(bz[v]!=tag) {
				if(!p[v]) return mc(u,v),aug(u,s),1;
				pa[v]=pa[p[v]]=-1;
				d[v]=1,d[p[v]]=0;
				dep[v]=dep[u]+1,dep[p[v]]=dep[u]+2;
				bz[v]=bz[p[v]]=tag;
				fa[v]=u,fa[p[v]]=v;
				*r++=p[v];
				continue;
			}
			if(d[v]!=1) {
				int rt=lca(u,v);
				for(int i=find(u); i!=rt; i=find(fa[i])) if(d[i]==1) d[i]=2,c1[i]=u,c2[i]=v,*r++=i,pa[i]=fa[i];
				for(int i=find(v); i!=rt; i=find(fa[i])) if(d[i]==1) d[i]=2,c1[i]=v,c2[i]=u,*r++=i,pa[i]=fa[i];
			}
		}
	}
	return 0;
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	// cerr.flags(cerr.fail());
	// cerr.setstate(cerr.failbit);
	cin>>n>>m;
	fo(i,1,m) cin>>x[i]>>y[i];
	fo(i,1,m) e[x[i]].pb(y[i]),e[y[i]].pb(x[i]);
	int ans=0;
	fo(i,1,n) if(!p[i]&&bfs(i)) ++ans;
	fo(i,1,n) if(p[i]) assert(p[p[i]]==i);
	cout<<ans<<'\n';
	fo(i,1,n) cout<<p[i]<<" \n"[i==n];
	return 0;
}
