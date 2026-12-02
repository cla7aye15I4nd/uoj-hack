#include <bits/stdc++.h>
using namespace std;
#define ls u<<1
#define rs u<<1|1
#define ll long long
#define ii pair<int,int>
#define vv vector<vector<int>>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << ": " << x << endl
#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound
#define i128 __int128
#define Time 1.0*clock()/CLOCKS_PER_SEC
#define pcnt(x) __builtin_popcount(x)
#define mem(a,goal) memset(a,(goal),sizeof(a))
#define rep(x,start,end) for(int x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()
ll rd()
{
    ll a=0; int f=0; char p=getchar();
    while(!isdigit(p)) { f |= p=='-'; p = getchar(); }
    while(isdigit(p)) { a = (a<<3) + (a<<1) + (p^48); p = getchar(); }
    return f ? -a : a;
}
const int INF = 998244353;
const int P   = 998244353;
const int N   = 1e6+5;

int n,m;
vector<ii >G[N];
vector<int >Q;
int dis[N],mx,root,nroot;
int pat[N];
int ans[N];
bool col[N];
int len;
int siz[N],tot[N];
void dfs1(int u,int fa){
    pat[u]=fa;
    if(dis[u]>dis[nroot]&&col[u])    nroot=u;   
    for(auto [v,w]:G[u]){
        if(v==fa)   continue;
        dis[v]=dis[u]+w;
        dfs1(v,u);
    }
}
void dfs2(int u,int fa){
    if(col[u]&&dis[u]==len) siz[u]=1;
    if(col[u])  tot[u]=1;
    for(auto [v,w]:G[u]){
        if(v==fa)   continue;
        dfs2(v,u);
        siz[u]+=siz[v];
        tot[u]+=tot[v];
    }
    ans[u]=tot[u];
}
void dfs3(int u,int fa,int c){
    if(siz[u])  ans[u]+=c;
    int cnt=0;
    for(auto [v,w]:G[u]){
        if(v==fa)   continue;
        cnt+=siz[v]>0;
    }
    if(cnt>=2)   return ;
    for(auto [v,w]:G[u]){
        if(v==fa)   continue;
        dfs3(v,u,c);
    }
}
int main()
{
    n=rd(); m=rd();
    for(int i=1;i<=m;++i)   Q.pub(rd());
    for(int i=1;i<n;++i){
        int x=rd(); int y=rd(); int z=rd()*2;
        G[x].pub(ii(y,z)); G[y].pub(ii(x,z));
    }
    for(auto v:Q)   col[v]=true;

    root=Q[0];
    dis[root]=0;   nroot=root;
    dfs1(root,0);
    root=nroot;
    
    dis[root]=0;    nroot=root;
    dfs1(root,0);
    root=nroot;
    
    len=dis[root]/2;
    while(dis[pat[root]]>=len)    root=pat[root];
    if(dis[root]!=len){
        int x=root; int y=pat[x];   int w;
        for(auto [v,z]:G[x])    if(v==y)    w=z;
        G[x].erase(find(all(G[x]),ii(y,w)));
        G[y].erase(find(all(G[y]),ii(x,w)));
        root=n+1;
        G[x].pub({root,dis[x]-len});
        G[root].pub({x,dis[x]-len});
        G[y].pub({root,len-dis[y]});
        G[root].pub({y,len-dis[y]});
    }
    
    dis[root]=0;    nroot=root;
    dfs1(root,0);
    dfs2(root,0);

    Q.clear();
    for(auto [v,w]:G[root]){
        if(siz[v])  Q.pub(v);
    }
    if(sz(Q)==2){
        int a=Q[0]; int b=Q[1];
        dfs3(a,root,tot[b]);
        dfs3(b,root,tot[a]);
    }
    ans[root]=m;

    int res=0;
    for(int i=1;i<=n;++i){
        if(col[i])  continue;
        if(ans[i]>mx)   mx=ans[i],res=0;
        if(ans[i]==mx)  res++;
    }
    cout<<mx<<" "<<res;

    return 0;
}
