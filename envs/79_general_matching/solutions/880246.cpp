#include <bits/stdc++.h>
using namespace std;
const int N=1e3+5;
int n,m;
vector<int> G[N];
int mc[N],vis[N],pre[N],fa[N],bz[N],bzc;
int getfa(int x) {
    if(fa[x]==x) return x;
    return fa[x]=getfa(fa[x]);
}
void work(int rt) {
    for(int i=1;i<=n;++i) vis[i]=0,fa[i]=i;
    queue<int> q; q.push(rt),vis[rt]=1,pre[rt]=0;
    while(q.size()) {
        int u=q.front(); q.pop();
        for(int v:G[u]) {
            if(!vis[v]) {
                if(mc[v]) {
                    int t=mc[v];
                    vis[v]=2,vis[t]=1;
                    pre[t]=u;
                    q.push(t);
                }
                else {
                    int lst=v;
                    while(u) {
                        mc[lst]=u;
                        swap(lst,mc[u]),u=pre[u];
                    }
                    return;
                }
            }
            else if(vis[v]==1 && getfa(u)!=getfa(v)) {
                auto lca=[&](int x,int y) -> int{
                    ++bzc;
                    while(1) {
                        x=getfa(x),y=getfa(y);
                        if(bz[x]==bzc) return x;
                        bz[x]=bzc;
                        x=pre[x];
                        if(y) swap(x,y); // 确保在 O(环长) 内找到 LCA
                    }
                };
                auto blossom=[&](int x,int y,int r) -> void{ 
                    // 这里复杂度有疑问，跳的时候暴力跳为什么均摊 O(m)? 可能与并查集有关。不过反正至多是 O(n^3) 所以能用就行
                    while(getfa(x)!=r) {
                        int t=mc[x];
                        pre[t]=y;
                        fa[x]=fa[t]=r;
                        if(vis[t]==2) {vis[t]=1; q.push(t);}
                        x=pre[x],y=t;
                    }
                };
                int r=lca(u,v);
                blossom(u,v,r);
                blossom(v,u,r);
            }
        }
    }
}
int main() {
    // freopen(".in","r",stdin);
    ios::sync_with_stdio(0); cin.tie(0);
    cin>>n>>m;
    for(int i=1;i<=m;++i) {
        int u,v; cin>>u>>v;
        G[u].push_back(v),G[v].push_back(u);
    }
    for(int i=1;i<=n;++i) {
        if(!mc[i]) work(i);
    }
    int ans=0;
    for(int i=1;i<=n;++i) {
        ans+=(mc[i]>0);
    } 
    cout<<ans/2<<'\n';
    for(int i=1;i<=n;++i) {
        cout<<mc[i]<<' ';
    }
}
