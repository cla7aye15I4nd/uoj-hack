#include <bits/stdc++.h>
using namespace std;
//#define int long long
#define N 100005
#define M 18
//#define bs 19260817
//#define mod 1000000007
int n,m;
struct g_info{
    int to,vl;
};
vector<g_info> g[N];
bool mrk[N];
int dist[N];
int dep[N];
int up[N][M+2];
int l[N],r[N],indx;
int id[N];
int d[N];
void dfs0(int x,int fa){
    dep[x]=dep[fa]+1;
    up[x][0]=fa;
    for(int i=1;i<=M;i++)
        up[x][i]=up[up[x][i-1]][i-1];
    l[x]=++indx;
    id[indx]=x;
    for(auto[to,vl]:g[x]){
        if(to==fa) continue;
        d[to]=d[x]+vl;
        dfs0(to,x);
    }
    r[x]=indx;
}
int LCA(int x,int y){
    if(x<0||y<0) return -1;
    if(dep[x]>dep[y]) swap(x,y);
    for(int i=M;i>=0;i--)
        if(dep[up[y][i]]>=dep[x])
            y=up[y][i];
    for(int i=M;i>=0;i--)
        if(up[x][i]!=up[y][i])
            x=up[x][i],y=up[y][i];
    return x==y?x:up[x][0];
}
struct seg{
    int mx,pos,tag;
    void _tg(int k){
        mx+=k;tag+=k;
    }
}tr[N<<2];
seg Up(seg ls,seg rs){
    if(ls.mx>rs.mx) return {ls.mx,ls.pos,0};
    else if(ls.mx<rs.mx) return {rs.mx,rs.pos,0};
    else return {ls.mx,LCA(ls.pos,rs.pos),0};
}
void down(int p,int ls,int rs){
    tr[ls]._tg(tr[p].tag);
    tr[rs]._tg(tr[p].tag);
    tr[p].tag=0;
}
void build(int L,int R,int p){
    if(L==R){
        if(mrk[id[L]])
            tr[p]={d[id[L]],id[L],0};
        else tr[p]={(int)-1e8,-1,0};
        return ;
    }
    int mid=(L+R)>>1;
    build(L,mid,p<<1);
    build(mid+1,R,p<<1|1);
    tr[p]=Up(tr[p<<1],tr[p<<1|1]);
}
void update(int L,int R,int p,int lx,int rx,int k){
    if(L==lx&&rx==R){
        tr[p]._tg(k);
        return ;
    }
    down(p,p<<1,p<<1|1);
    int mid=(L+R)>>1;
    if(lx<=mid) update(L,mid,p<<1,lx,min(mid,rx),k);
    if(rx>mid) update(mid+1,R,p<<1|1,max(mid+1,lx),rx,k);
    tr[p]=Up(tr[p<<1],tr[p<<1|1]);
}
seg query(int L,int R,int p,int lx,int rx){
    if(L==lx&&rx==R)
        return tr[p];
    down(p,p<<1,p<<1|1);
    int mid=(L+R)>>1;
    if(rx<=mid) return query(L,mid,p<<1,lx,rx);
    else if(lx>mid) return query(mid+1,R,p<<1|1,lx,rx);
    else return Up(
    query(L,mid,p<<1,lx,mid),query(mid+1,R,p<<1|1,mid+1,rx));
    tr[p]=Up(tr[p<<1],tr[p<<1|1]);
}
bool chk(int L,int R,int p,int lx,int rx,int k){
    if(L==lx&&rx==R)
        return tr[p].mx==k;
    down(p,p<<1,p<<1|1);
    int mid=(L+R)>>1;
    if(rx<=mid) return chk(L,mid,p<<1,lx,rx,k);
    else if(lx>mid) return chk(mid+1,R,p<<1|1,lx,rx,k);
    else return chk(L,mid,p<<1,lx,mid,k)|chk(mid+1,R,p<<1|1,mid+1,rx,k);
}
void dfs(int x,int fa){
    if(mrk[x]){
        seg res=query(1,n,1,l[x],r[x]);
        if(res.mx<tr[1].mx){
            int y=x;
            for(int i=__lg(dep[x]+1);i>=0;i--)
            if(up[y][i]&&
            !chk(1,n,1,l[up[y][i]],r[up[y][i]],tr[1].mx))
                y=up[y][i];
            y=up[y][0];
            dist[x]=query(1,n,1,l[y],r[y]).pos;
            if(dist[x]!=tr[1].pos)
                dist[x]=y;
        }
        else if(res.pos==tr[1].pos)
            dist[x]=tr[1].pos;
    }
    for(auto[to,vl]:g[x])
    if(to!=fa){
        update(1,n,1,l[to],r[to],-vl);
        if(l[to]>1) update(1,n,1,1,l[to]-1,vl);
        if(r[to]<n) update(1,n,1,r[to]+1,n,vl);
        dfs(to,x);
        update(1,n,1,l[to],r[to],vl);
        if(l[to]>1) update(1,n,1,1,l[to]-1,-vl);
        if(r[to]<n) update(1,n,1,r[to]+1,n,-vl);
    }
}
int pre[N];
int ans,cnt;
void dfs_ans(int x,int fa){
    for(auto[to,vl]:g[x])
    if(to!=fa){
        dfs_ans(to,x);
        pre[x]+=pre[to];
    }
    if(mrk[x]) return;
    if(pre[x]>ans) ans=pre[x],cnt=1;
    else if(pre[x]==ans) cnt++;
}
signed main() {
    //freopen("ex_tree3.in","r",stdin);//txtcy
    //freopen("tree.out","w",stdout);//__builtin_popcount
    cin>>n>>m;
    int u,v,w;
    while(m--){
        scanf("%d",&u);
        mrk[u]=1;
    }
    for(int i=1;i<n;i++){
        scanf("%d%d%d",&u,&v,&w);
        g[u].push_back({v,w});
        g[v].push_back({u,w});
    }
    dfs0(1,0);
    build(1,n,1);
    dfs(1,0);
    for(int i=1;i<=n;i++)
    if(dist[i]>0&&dist[i]!=i){
        u=i,v=dist[i],w=LCA(u,v);
        //cout<<u<<" "<<v<<endl;
        pre[u]++;pre[v]++;
        pre[w]--;pre[up[w][0]]--;
    }
    dfs_ans(1,0);
    cout<<ans<<" "<<cnt<<endl;
    return 0;
}

