#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#include<bits/stdc++.h>
#define For(i,a,b) for(register int i=(a);i<=(b);++i)
#define Rep(i,a,b) for(register int i=(a);i>=(b);--i)
using namespace std;
inline int read()
{
    char c=getchar();int x=0;bool f=0;
    for(;!isdigit(c);c=getchar())f^=!(c^45);
    for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);
    if(f)x=-x;return x;
}
#define fi first
#define se second
#define pb push_back
#define mkp make_pair
typedef pair<int,int>pii;

#define maxn 1000005
int n,t[maxn<<1],m,k;
pii a[maxn];
struct BIT{
	int c[maxn<<1],pos,ans;
	inline void add(int x,int y){
		c[x]+=y;
		if(x<=pos)ans+=y;
	}
	inline int ask(int x){
		while(pos<x)++pos,ans+=c[pos];
		return ans;
	}
}t2;
// 维护 x<=mid&&y<=mid 与 y<=mid 
inline int get(int mid){
	// x>mid && y<=mid
	return t2.ask(mid);
}
vector<pii>q[maxn<<1];
signed main()
{
//	freopen("testdata1","r",stdin);
//	freopen("card.out","w",stdout);
	n=read(),k=read();
	For(i,1,n)a[i].fi=read(),t[++m]=a[i].fi;
	For(i,1,n)a[i].se=read(),t[++m]=a[i].se;
	sort(t+1,t+m+1),m=unique(t+1,t+m+1)-t-1;
	int lim=0,mx=m+1;
	For(i,1,n){
		a[i].fi=lower_bound(t+1,t+m+1,a[i].fi)-t;
		a[i].se=lower_bound(t+1,t+m+1,a[i].se)-t;
		if(max(a[i].fi,a[i].se)!=a[i].se)
			t2.add(max(a[i].fi,a[i].se),-1),t2.add(a[i].se,1);
		lim=max(lim,min(a[i].fi,a[i].se));
		if(a[i].fi<a[i].se) q[a[i].fi].pb(mkp(i,0));
		else q[a[i].se].pb(mkp(i,1));
		mx=min(mx,max(a[i].fi,a[i].se));
	}
//	cout<<"max "<<mx<<endl;
	int noww=0,res=2e9;
	// 一定要反的个数 
	For(i,1,mx)
	{
		// 枚举下界 min>=i
		bool done=0;
		while(get(lim)+noww>k){
			++lim;
			if(lim==m+1){
				done=1;
				break;
			}
		}
		if(done)break;
	//	cout<<i<<' '<<lim<<' '<<get(lim)<<' '<<noww<<endl;
		res=min(res,t[lim]-t[i]);
		// i -> i+1
		for(int j=0;j<q[i].size();++j){
			int u=q[i][j].fi,typ=q[i][j].se;
			if(typ==0){
				noww++;
				lim=max(lim,a[u].se);
			}else{
				lim=max(lim,a[u].fi);
			}
			if(max(a[u].fi,a[u].se)!=a[u].se)
				t2.add(max(a[u].fi,a[u].se),1),t2.add(a[u].se,-1);
		}
	}
	cout<<res;
    return 0;
}
/*
6 3
8 11 13 14 16 19
10 18 2 3 6 7
*/ 
