#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f3f3f3f3fll
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
template<typename Tx,typename Ty> inline void MIN(Tx &x,Ty y){if(x>y) x=y;}
template<typename Tx,typename Ty> inline void MAX(Tx &x,Ty y){if(x<y) x=y;}
template<typename T,int l,int r> struct type{
	mutable T num[r-l+1];typedef T *Tptr;
	constexpr operator Tptr() const {return num-l;}
};
bool M_S;
const int N=1000005;
int n;
vector<int> e[N];
#define ull unsigned long long
ull h[N];
ull myrnd(ull x){
	x^=x<<11,x^=x>>4,x^=x<<5,x^=x>>14;
	return x;
}
void dfs(int u,int fa){
	h[u]=114514;
	for(int v:e[u]) if(v!=fa) dfs(v,u),h[u]+=myrnd(h[v]);
}
void MAIN(){
	cin>>n;
	For(i,1,n-1){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	sort(h+1,h+n+1);
	cout<<unique(h+1,h+n+1)-h-1<<"\n";
}
bool M_T;
signed main(){
	// freopen(".in","r",stdin);
	// freopen(".out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0),cout.tie(0);
	double T_S=clock();MAIN();double T_T=clock();
	cerr<<"T:"<<(T_T-T_S)/CLOCKS_PER_SEC<<"s ";
	cerr<<"M:"<<(&M_S-&M_T)/1048576<<"MiB\n";
	return 0;
}


