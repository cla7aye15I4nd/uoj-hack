#include <iostream>
#include <cstring>
const int N=1e5+5;
int n,m,hed[N],tal[N<<1],wt[N<<1],nxt[N<<1],cnte;
int a[N],ex[N],f[N];
void de(int u,int v,int w) {tal[++cnte]=v,wt[cnte]=w,nxt[cnte]=hed[u],hed[u]=cnte;}
int dfn[N],dep[N],fa[N],sz[N],idx,st[20][N],tid[N],l2[N];
#define mid (lb+rb>>1)
int tr[N<<2],tg[N<<2];
void mt(int x,int t) {tr[x]+=t,tg[x]+=t;}
void pd(int x) {mt(x<<1,tg[x]),mt(x<<1|1,tg[x]),tg[x]=0;}
void pu(int x) {tr[x]=std::max(tr[x<<1],tr[x<<1|1]);}
void md1(int x,int t,int k,int lb,int rb)
{
	if(lb==rb) return tr[x]=k,void();
	pd(x);
	t<=mid?md1(x<<1,t,k,lb,mid):md1(x<<1|1,t,k,mid+1,rb);
	pu(x);
}
void md(int x,int l,int r,int k,int lb,int rb)
{
	if(l>r) return;
	if(l<=lb&&rb<=r) return mt(x,k);
	pd(x);
	if(l<=mid) md(x<<1,l,r,k,lb,mid);
	if(r>mid) md(x<<1|1,l,r,k,mid+1,rb);
	pu(x);
}
int qmx(int x,int l,int r,int lb,int rb)
{
	if(l>r) return 0;
	if(l<=lb&&rb<=r) return tr[x];
	pd(x);
	int ret=0;
	if(l<=mid) ret=qmx(x<<1,l,r,lb,mid);
	if(r>mid) ret=std::max(ret,qmx(x<<1|1,l,r,mid+1,rb));
	return ret;
}
int qsuf(int x,int t,int k,int lb,int rb)
{
	if(t<1||t>n||tr[x]<k) return -1;
	if(lb==rb) return tid[lb];
	pd(x);
	if(t>mid) return qsuf(x<<1|1,t,k,mid+1,rb);
	int ret=qsuf(x<<1,t,k,lb,mid);
	if(ret==-1) ret=qsuf(x<<1|1,t,k,mid+1,rb);
	return ret;
}
int qpre(int x,int t,int k,int lb,int rb)
{
	if(t<1||t>n||tr[x]<k) return -1;
	if(lb==rb) return tid[lb];
	pd(x);
	if(t<=mid) return qpre(x<<1,t,k,lb,mid);
	int ret=qpre(x<<1|1,t,k,mid+1,rb);
	if(ret==-1) ret=qpre(x<<1,t,k,lb,mid);
	return ret;
}
#undef mid
#define cmax(x,y) (dep[x]<dep[y]?x:y)
void dfs0(int x,int dis)
{
	st[0][dfn[x]=++idx]=fa[x],sz[x]=1;
	if(ex[x]) md1(1,dfn[x],dis,1,n),tid[idx]=x;
	else tid[idx]=-1;
	for(int i=hed[x],v;i;i=nxt[i]) if(!dfn[v=tal[i]])
		fa[v]=x,dep[v]=dep[x]+1,dfs0(v,dis+wt[i]),sz[x]+=sz[v];
}
void init()
{
	for(int i=2;i<=n;i++) l2[i]=l2[i>>1]+1;
	dfs0(1,0);
	for(int i=1;i<=l2[n];i++) for(int j=1;j+(1<<i)-1<=n;j++)
		st[i][j]=cmax(st[i-1][j],st[i-1][j+(1<<i-1)]);
}
int lca(int x,int y)
{
	if(x==y) return x;
	x=dfn[x],y=dfn[y];
	if(x>y) std::swap(x,y);
	x++;
	int d=l2[y-x+1];
	return cmax(st[d][x],st[d][y-(1<<d)+1]);
}
#undef cmax
void add(int x,int y)
{
	int lc=lca(x,y);
	f[x]++,f[y]++,f[lc]--,f[fa[lc]]--;
}
bool checkin(int x,int y) {return dfn[y]<dfn[x]&&dfn[x]<dfn[y]+sz[y];}
int gmid(int x,int u,int v)
{
	if(u==v) return u;
	int l1=lca(x,u),l2=lca(x,v);
	if(l1==l2) return lca(u,v);
	if(checkin(l1,l2)) return l1;
	if(checkin(l2,l1)) return l2;
	return x;
}
void dfs1(int x,int la)
{
	if(ex[x])
	{
		int mx=tr[1],cc=0;
		for(int i=hed[x],v;i;i=nxt[i]) if((v=tal[i])!=la)
			cc+=qmx(1,dfn[v],dfn[v]+sz[v]-1,1,n)==mx;
		int pre=qpre(1,dfn[x]-1,mx,1,n),sub=qsuf(1,dfn[x]+1,mx,1,n),
			bus=qpre(1,dfn[x]+sz[x]-1,mx,1,n),suf=qsuf(1,dfn[x]+sz[x],mx,1,n);
		if(cc==1)
		{
			if(pre==-1&&suf==-1)
				f[lca(sub,bus)]++,f[fa[x]]--;
		}
		if(!cc)
		{
			if(pre!=-1&&suf!=-1) add(gmid(x,pre,suf),x);
			else if(pre!=-1) add(gmid(x,pre,qsuf(1,1,mx,1,n)),x);
			else if(suf!=-1) add(gmid(x,suf,qpre(1,n,mx,1,n)),x);
		}
	}
	for(int i=hed[x],v;i;i=nxt[i]) if((v=tal[i])!=la)
	{
		md(1,1,dfn[v]-1,wt[i],1,n),md(1,dfn[v]+sz[v],n,wt[i],1,n);
		md(1,dfn[v],dfn[v]+sz[v]-1,-wt[i],1,n);
		dfs1(v,x);
		md(1,1,dfn[v]-1,-wt[i],1,n),md(1,dfn[v]+sz[v],n,-wt[i],1,n);
		md(1,dfn[v],dfn[v]+sz[v]-1,wt[i],1,n);
	}
}
int ans,cnt;
void solve(int x,int la)
{
	for(int i=hed[x],v;i;i=nxt[i]) if((v=tal[i])!=la)
		solve(v,x),f[x]+=f[v];
	if(!ex[x])
	{
		if(f[x]>ans) ans=f[x],cnt=0;
		if(f[x]==ans) cnt++;
	}
}
signed main()
{
	std::ios::sync_with_stdio(0);
	std::cin.tie(0),std::cout.tie(0);
//	freopen("tree.in","r",stdin);
//	freopen("tree.out","w",stdout);
	memset(tr,-0x3f,sizeof tr);
	std::cin>>n>>m;
	for(int i=1;i<=m;i++) std::cin>>a[i],ex[a[i]]=1;
	for(int i=1,u,v,w;i<n;i++) std::cin>>u>>v>>w,de(u,v,w),de(v,u,w);
	init();
	dfs1(1,0);
	solve(1,0);
	std::cout<<ans<<' '<<cnt;
}
