#include<bits/stdc++.h>
#define rep(i, j, k) for(int i=(j); i<=(k); ++i)
#define per(i, j, k) for(int i=(j); i>=(k); --i)
#define aprint(a, len) cout<<#a<<"="; rep(i, 0, len-1) cout<<(a)[i]<<' '; cout<<endl
using namespace std;
namespace DEBUG{
  template<class T> void _debug(const char *s, T x) {cout<<s<<'='<<x<<endl;}
  template<class F, class... Nxt> void _debug(const char *s, F x, Nxt... nxt){
    int d=0;
    while(*s!=',' || d) d+=*s=='(', d-=*s==')', cout<<*s++;
       cout<<'='<<x<<',';
    _debug(s+1, nxt...);
  }
  template<class T> ostream& operator<<(ostream &c , vector<T> v){
    c<<'[';
    for(auto x:v) c<<x<<", ";
    return c<<']';
  }
  #define debug(...) _debug(#__VA_ARGS__, __VA_ARGS__)
} using namespace DEBUG;
#define siz(x) (int)x.size()
using pa=pair<int, int>;
const int N=1e5+3;
int n, m, ru, rv, dl[N], dr[N], mxd[N], dis[N], fa[N], pre[N], nxt[N], siz[N], z[N], f[N], mx, cnt;
bool is_d[N], in[N], cd[N];
vector<pa> G[N];
vector<int> cy;

void dfs1(int u, int pre){
  if(is_d[u] && dis[u]>dis[ru]) ru=u; 
  for(auto [v, w]:G[u]) if(v!=pre){
    dis[v]=dis[u]+w;
    dfs1(v, u);
  }
}

void dfs2(int u, int pre){
  fa[u]=pre;
  if(is_d[u] && dis[u]>dis[rv]) rv=u;
  for(auto [v, w]:G[u]) if(v!=pre){
    dis[v]=dis[u]+w;
    dfs2(v, u);
  }
}

void dfs3(int u, int pre, int rt){
  if(is_d[u]) mxd[rt]=max(mxd[rt], dis[u]), ++siz[rt], ++f[u];
  for(auto [v, w]:G[u]) if(v!=pre && !in[v]){
    dis[v]=dis[u]+w;
    dfs3(v, u, rt);
    f[u]+=f[v];
  }
}

signed main(){
  cin.tie(0)->sync_with_stdio(0);
  cin>>n>>m;
  while(m--){
    int x; cin>>x;
    is_d[x]=1;
  }
  rep(i, 2, n){
    int u, v, w;
    cin>>u>>v>>w;
    G[u].emplace_back(v, w);
    G[v].emplace_back(u, w);
  }
  dfs1(1, 0);
  dis[ru]=0;
  dfs2(ru, 0);
  for(int i=rv; i!=ru; i=fa[i])
    cy.emplace_back(i);
  cy.emplace_back(ru);
  reverse(cy.begin(), cy.end());
  for(auto x:cy) in[x]=1, dl[x]=dis[x], dr[x]=dis[rv]-dis[x];
  // debug(cy);
  // for(auto x:cy) debug(x, dl[x], dr[x]);
  for(auto x:cy) dis[x]=0, dfs3(x, 0, x), cd[x]=mxd[x]==min(dl[x], dr[x]);
  rep(i, 0, siz(cy)-1){
    int u=cy[i];
    pre[i]=dl[u]<=dr[u] && cd[u]? i : pre[i-1];
  }
  per(i, siz(cy)-1, 0){
    int u=cy[i];
    nxt[i]=dl[u]>=dr[u] && cd[u]? i : nxt[i+1];
  }
  rep(i, 0, siz(cy)-1){
    int u=cy[i];
    // debug(u, dl[u], dr[u]);
    if(dl[u]<dr[u]){
      // debug(i, nxt[i], siz[u]);
      z[i]+=siz[u];
      z[nxt[i]+1]-=siz[u];
    } else if(dr[u]<dl[u]){
      // debug(pre[i], i, siz[u]);
      z[pre[i]]+=siz[u];
      z[i+1]-=siz[u];
    } else z[i]+=siz[u], z[i+1]-=siz[u];
  }
  rep(i, 1, siz(cy)-1) z[i]+=z[i-1];
  rep(i, 0, siz(cy)-1) f[cy[i]]=z[i];
  rep(i, 1, n) if(!is_d[i]) mx=max(mx, f[i]);
  // debug(mx);
  rep(i, 1, n) if(!is_d[i] && f[i]==mx) ++cnt;
  cout<<mx<<' '<<cnt;
}

/*
求出直径
对于每颗子树 到两个直径的路径长度最值 dl dr
子树内的最大长度 mxd
*/

