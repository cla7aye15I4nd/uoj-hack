#include<bits/stdc++.h>
#define pb push_back 
#define F(i,j,k) for(int i=j;i<=k;i++)
#define N 100005
using namespace std;
int T,n,m,c,x_[]={-1,0,1,-1,1,-1,0,1,0,-2,2,0},y_[]={-1,-1,-1,0,0,1,1,1,2,0,0,-2},blocks,son[N*17];
int dfn[N*17],low[N*17],dn,cut;
struct node{int x,y;}a[N];
struct pnt{int x,y,num;bool a;}b[N*17];int bt;
inline void A(int x,int y,bool a){if(x>=1&&x<=n&&y>=1&&y<=m)b[++bt]={x,y,0,a};}
vector<int>t[N*17];
inline void dfs(int u){
	dfn[u]=low[u]=++dn,son[u]=0;
	bool sf=0;
	for(int v:t[u])if(!b[v].a){
		if(!dfn[v])dfs(v),son[u]++,low[u]=min(low[u],low[v]),sf|=low[v]>=dfn[u];
		else low[u]=min(low[u],dfn[v]);
	}
	cut+=sf;
}
inline void solve(){
	bt=blocks=dn=cut=0;
	cin>>n>>m>>c;
	F(i,1,c){
		int x,y;cin>>x>>y;
		F(j,0,11)A(x+x_[j],y+y_[j],0);
		A(x,y,1),A(1,y,0),A(n,y,0),A(x,1,0),A(x,m,0);
	}
	A(1,1,0),A(1,2,0),A(1,3,0),A(1,m-2,0),A(1,m-1,0),A(1,m,0),A(2,1,0),A(2,2,0),A(2,3,0),A(2,m-2,0),A(2,m-1,0),A(2,m,0),A(3,1,0),A(3,2,0),A(3,3,0),A(3,m-2,0),A(3,m-1,0),A(3,m,0),A(n-2,1,0),A(n-2,2,0),A(n-2,3,0),A(n-2,m-2,0),A(n-2,m-1,0),A(n-2,m,0),A(n-1,1,0),A(n-1,2,0),A(n-1,3,0),A(n-1,m-2,0),A(n-1,m-1,0),A(n-1,m,0),A(n,1,0),A(n,2,0),A(n,3,0),A(n,m-2,0),A(n,m-1,0),A(n,m,0),sort(b+1,b+bt+1,[](pnt x,pnt y){return x.x==y.x?x.y==y.y?x.a>y.a:x.y<y.y:x.x<y.x;});
	int res=bt;bt=0;
	F(i,1,res)if(b[i].x!=b[i-1].x||b[i].y!=b[i-1].y)b[++bt]=b[i],b[bt].num=bt;
	F(i,1,bt)t[i].clear(),dfn[i]=0;
	F(i,2,bt)if(b[i-1].x==b[i].x)t[i-1].pb(i),t[i].pb(i-1);
	sort(b+1,b+bt+1,[](pnt x,pnt y){return x.y==y.y?x.x<y.x:x.y<y.y;});
	F(i,2,bt)if(b[i-1].y==b[i].y)t[b[i-1].num].pb(b[i].num),t[b[i].num].pb(b[i-1].num);
	sort(b+1,b+bt+1,[](pnt x,pnt y){return x.num<y.num;});
	F(i,1,bt)if(!b[i].a&&!dfn[i])dfs(i),blocks++,cut-=son[i]==1;
	if(blocks>1)cout<<"0\n";
	else if(cut)cout<<"1\n";
	else if(1ll*n*m-c<=2)cout<<"-1\n";
	else cout<<"2\n";
}
int main(){for(ios::sync_with_stdio(0),cin.tie(0),cout.tie(0),cin>>T;T;T--)solve();}
