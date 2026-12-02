// 我他妈到底为什么要在 NOI 前写这个题
#include <bits/stdc++.h>
#define ll long long
#define debug(...) fprintf(stderr,__VA_ARGS__)
using namespace std;

inline static int read(){
    int sum=0,neg=0,ch=getchar();
    while(!isdigit(ch)) neg|=(ch=='-'),ch=getchar();
    while(isdigit(ch)) sum=sum*10+(ch^48),ch=getchar();
    return neg?-sum:sum;
}

struct Dat{
    int x,y; ll f(){return x>=0&&y>=0?(ll)x<<30|y:LLONG_MAX;}
    Dat operator+(Dat t)const{return {x+t.x,y+t.y};}
    bool operator==(Dat t)const{return x==t.x && y==t.y;}
};

constexpr Dat dir[8]={{-1,0},{0,-1},{0,1},{1,0},{-1,-1},{-1,1},{1,-1},{1,1}};
struct HashMap{
    static constexpr int mod=14722637;
    struct{Dat key; int nxt;}node[11000005]; int head[mod],cnt;
    void clear(){for(int i=1;i<=cnt;i++) head[node[i].key.f()%mod]=0; cnt=0;}
    int insert(Dat x){
        for(int p=head[x.f()%mod];p;p=node[p].nxt)
            if(node[p].key==x) return p;
        return node[++cnt]={x,head[x.f()%mod]},head[x.f()%mod]=cnt;
    }
    int find(Dat x){
        if(x.x>=0 || x.y>=0) for(int p=head[x.f()%mod];p;p=node[p].nxt)
            if(node[p].key==x) return p; return 0;
    }
}Set;
struct{int x,y;}a[100005]; int m,col[11000005]; bool vis[1400000],Flag;
int lx[300005],ly[300005],e[11000005][8],dfn[11000005],low[11000005],dcnt;
void tarjan(int u,int S){
    dfn[u]=low[u]=++dcnt; int son=0;
    for(int i=0,v;i<4;i++) if(col[v=e[u][i]]==S){
        if(!dfn[v]){
            tarjan(v,S),low[u]=min(low[u],low[v]),son++;
            // if(dfn[u]>1 && low[v]>=dfn[u]){
            //     debug("(%d,%d)\n",Dat{Set.node[u].key).first,Dat{Set.node[u].key).second);
            //     debug("(%d,%d)\n",Dat{Set.node[v].key).first,Dat{Set.node[v].key).second);
            //     exit(0);
            // }
            Flag|=dfn[u]>1 && low[v]>=dfn[u];
        }else low[u]=min(low[u],dfn[v]);
    } Flag|=son>1 && dfn[u]==1;
}
void solve(int S,int&Ans){
    static int T,q0[1400000],q1[11000005]; int h=1,t=1,L=0; bool flag=0; T++,dcnt=0,vis[S]=1,col[S]=-T;
    for(q0[1]=S;h<=t;h++) for(int i=0,u=q0[h],v;i<8;i++) if((v=e[u][i])<=m && !vis[v]) vis[v]=1,col[v]=-T,q0[++t]=v;
    for(int i=1,id;i<=t;i++) for(int x=-2;x<=2;x++) for(int y=-2;y<=2;y++){
        // debug("%d %d\n",Dat{Set.node[q0[i]].key).first,Dat{Set.node[q0[i]].key).second);
        // if(Set.node[q0[i]].key.x==29 && Set.node[q0[i]].key.y==7 && x==-1 && y==-1)
        //     debug("QAQ [%lld]\n",(Set.node[q0[i]].key+Dat{x,y)).f);
        // if(Set.find(Set.node[q0[i]].key+Dat{x,y))==424) debug("QAQ"),abort();
        if((x||y) && (id=Set.find(Set.node[q0[i]].key+Dat{x,y})) && abs(col[id])!=T) col[id]=T,q1[++L]=id,dfn[id]=0;
    }
    // for(int i=1;Ans && i<=L;i++) 
    //     debug("%d %d | ",Set.node[q1[i]].key.x,Set.node[q1[i]].key.y); debug("\n");
    for(int i=1;Ans && i<=L;i++) if(!dfn[q1[i]]) Ans=flag?0:(tarjan(q1[i],T),2-Flag),flag=1;
    // debug("%d\n",Ans);
    // exit(0);
}
// #define Clear(x) memset(x,0,sizeof(x))
signed main(){
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    for(int T=read();T;Set.clear(),T--,Flag=0){
        int H=read(),W=read(),n=read(),Vx=2,Vy=2; ll siz=(ll)H*W-n;
        lx[1]=ly[1]=1,lx[2]=H,ly[2]=W;
        for(int i=1,x,y;i<=n;lx[++Vx]=x,ly[++Vy]=y,i++){
            x=read(),y=read(),a[i]={x,y};
            if(x>1) lx[++Vx]=x-1; if(x<H) lx[++Vx]=x+1;
            if(y>1) ly[++Vy]=y-1; if(y<W) ly[++Vy]=y+1;
        } if(siz<2){puts("-1"); continue;}
        sort(lx+1,lx+Vx+1),Vx=unique(lx+1,lx+Vx+1)-lx;
        sort(ly+1,ly+Vy+1),Vy=unique(ly+1,ly+Vy+1)-ly;
        for(int i=1;i<=n;i++){
            a[i].x=lower_bound(lx+1,lx+Vx,a[i].x)-lx;
            a[i].y=lower_bound(ly+1,ly+Vy,a[i].y)-ly;
            // debug("%d %d\n",a[i].x,a[i].y);
            Set.insert(Dat{a[i].x,a[i].y});
        }
        if(H==1||W==1){
            static int vis[300005]; int cnt=0; for(int i=1;i<=n;i++) vis[a[i].x+a[i].y]=T;
            vis[1]=T; for(int i=2;i<=Vx+Vy-2 && cnt<2;i++) cnt+=(vis[i-1]==T && vis[i]!=T);
            puts(cnt==2?"0":(siz>2?"1":"-1")); continue;
        }
        for(int i=0;i<=Vy;i++) Set.insert(Dat{0,i}),Set.insert(Dat{Vx,i});
        for(int i=0;i<=Vx;i++) Set.insert(Dat{i,0}),Set.insert(Dat{i,Vy}); m=Set.cnt;
        for(int i=1,x,y;i<=m;i++) for(int _x=-2;_x<=2;_x++) for(int _y=-2;_y<=2;_y++) if(_x||_y){
            x=Set.node[i].key.x+_x,y=Set.node[i].key.y+_y;
            if(0<x && x<Vx && 0<y && y<Vy) Set.insert(Dat{x,y});
            // if(x==28 && y==6) debug("QAQ [%d]\n",Set.insert(Dat{x,y)));
        }
        memset(vis,0,m+1),*vis=1; int Ans=2;
        for(int i=1;i<=Set.cnt;i++) for(int j=0;j<8;j++) e[i][j]=Set.find(Set.node[i].key+dir[j]);
        for(int i=1;i<=n && Ans;i++) if(!vis[i]) solve(i,Ans); printf("%d\n",Ans==2 && siz==2?-1:Ans);
    } return 0;
}

