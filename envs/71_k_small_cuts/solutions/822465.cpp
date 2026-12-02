#include<bits/stdc++.h>
#define int long long
#define ldb double
using namespace std;
typedef pair<int,int> PII;
inline int read(){
	int x=0,f=1;char ch;
	while(!isdigit(ch=getchar()))if(ch=='-')f=-f;
	do x=(x<<1)+(x<<3)+(ch^48);while(isdigit(ch=getchar()));
	return x*f;
}
int n,m,s,t,K;
int U[300005],V[300005],W[300005];
namespace solver1{
    int vis[55],g[1048577];
    vector<int>G[55];
    void dfs(int x){
        vis[x]=1;
        for(int v:G[x])
            if(!vis[v])dfs(v);
    }
    void main(){
        int S=(1<<m)-1,cnt=0;
        for(int i=0;i<=S;++i){
            int v=0;
            for(int j=1;j<=n;++j)vis[j]=0,G[j].clear();
            for(int j=0;j<m;++j)
                if((i>>j)&1)v+=W[j];
                else G[U[j]].push_back(V[j]);
            dfs(s);
            if(!vis[t])g[++cnt]=v;
        }
        sort(g+1,g+cnt+1);
        if(cnt<K){
            for(int i=1;i<=cnt;++i)printf("%lld\n",g[i]);
            puts("-1");
        }
        else{
            for(int i=1;i<=K;++i)printf("%lld\n",g[i]);
        }
    }
}
namespace solver2{
    const int INF=1e18;
    struct node{int x,y,z;};
    bool operator<(const node &i,const node &j){return i.x>j.x;}
    PII A[150005];
    void main(){
        int ans=0;
        priority_queue<node>Q;
        for(int i=0;i<m;++i){
            int u=U[i],v=V[i];
            if(u!=s&&v!=t)swap(u,v);
            if(u==s)A[v].first=W[i];
            else A[u].second=W[i];
        }
        for(int i=1;i<=n;++i){
            if(i==s||i==t){
                A[i]=PII(INF,INF);
                continue;
            }
            if(A[i].first>A[i].second)swap(A[i].first,A[i].second);
            ans+=A[i].first,A[i].first=A[i].second-A[i].first;
        }
        sort(A+1,A+n+1);
        printf("%lld\n",ans),K--;
        Q.push((node){ans+A[1].first,1,1});
        while(K--&&!Q.empty()){
            node x=Q.top();Q.pop();
            if(x.x>INF)break;
            printf("%lld\n",x.x);
            if(x.y==1)Q.push((node){x.x-A[x.z].first+A[x.z].second,2,x.z});
            if(x.y==1&&x.z<n)Q.push((node){x.x-A[x.z].first+A[x.z+1].first,1,x.z+1});
            if(x.z<n)Q.push((node){x.x+A[x.z+1].first,1,x.z+1});
        }
        if(~K)puts("-1");
    }
}
namespace solver3{
    const int N=55,M=1.5e3+5,INF=1e18;
    struct graph{
        int em,s,t,flow,h[N],cur[N],d[N],vis[N],q[N],in[M];
        struct edge{int v,w,nxt;}e[M<<1];
        inline void add(int u,int v,int w){
            e[++em]=(edge){v,w,h[u]},h[u]=em;
            e[++em]=(edge){u,0,h[v]},h[v]=em;
        }
        int dfs(int x,int mf){
            if(x==t)return mf;
            int res=0;
            for(int& i=cur[x];i;i=e[i].nxt){
                int v=e[i].v,w=e[i].w;
                if(d[v]==d[x]+1&&w){
                    int dd=dfs(v,min(mf,w));
                    e[i].w-=dd,e[i^1].w+=dd,mf-=dd,res+=dd;
                    if(!mf)break;
                }
            }
            if(!res)d[x]=-1;
            return res;
        }
        bool bfs(){
            for(int i=1;i<=n;++i)d[i]=-1,cur[i]=h[i];
            d[s]=0,q[1]=s;
            for(int l=0,r=1;l<r;){
                int x=q[++l];
                for(int i=h[x];i;i=e[i].nxt){
                    int v=e[i].v;
                    if(d[v]==-1&&e[i].w){
                        d[v]=d[x]+1;
                        if(v==t)return 1;
                        q[++r]=v;
                    }
                }
            }
            return d[t]!=-1;
        }
        int dinic(int _s,int _t){
            s=_s,t=_t,flow=0;
            while(flow<INF&&bfs())flow+=dfs(s,INF);
            return flow;
        }
        void cut(){
            bfs();
            for(int i=0;i<m;++i)
                if(d[U[i]]>=0&&d[V[i]]<0)in[i]=1;
                else in[i]=0;
        }
    }G1,G2,G3;
    struct node{
        int id,sum,vx[N],vy[N],vix[M],viy[M];
        void run(){
            G2=G1,sum=0,id=m;
            for(int i=0;i<m;++i){
                G2.e[i*2+3].w=0;
                if(vix[i])sum+=W[i],G2.e[i*2+2].w=0;
                else if(viy[i])G2.e[i*2+2].w=INF;
                else G2.e[i*2+2].w=W[i];
            }
            sum+=G2.dinic(s,t);
            G2.cut();
            int mn=INF;
            for(int i=1;i<=n;++i)vx[i]=vy[i]=0;
            for(int i=0;i<m;++i)if(!vix[i]&&!viy[i]){
                if(G2.in[i]){
                    if(!vx[U[i]]){
                        vx[U[i]]=1;
                        G3=G2;
                        int ex=G3.dinic(s,U[i]);
                        if(ex<mn)mn=ex,id=i;
                    }
                    if(!vy[V[i]]){
                        vy[V[i]]=1;
                        G3=G2;
                        int ex=G3.dinic(V[i],t);
                        if(ex<mn)mn=ex,id=i;
                    }
                }
                else if(W[i]<mn)mn=W[i],id=i;
            }
            sum+=mn;
        }
    }A;
    bool operator<(const node &i,const node &j){return i.sum>j.sum;}
    void main(){
        priority_queue<node>Q;
        G1.em=1;
        for(int i=0;i<m;++i)
            G1.add(U[i],V[i],W[i]);
        G2=G1;
        printf("%lld\n",G2.dinic(s,t)),K--;
        A.run();
        if(A.sum<INF)Q.push(A);
        while(K--&&!Q.empty()){
            node x=Q.top();Q.pop();
            printf("%lld\n",x.sum);
            A=x,A.vix[x.id]=1,A.run();
            if(A.sum<INF)Q.push(A);
            A=x,A.viy[x.id]=1,A.run();
            if(A.sum<INF)Q.push(A);
        }
        if(~K)puts("-1");
    }
}
signed main(){
    n=read(),m=read(),s=read(),t=read(),K=read();
    for(int i=0;i<m;++i)
        U[i]=read(),V[i]=read(),W[i]=read();
    if(m<=20)solver1::main();
    else if(n>50||K>100)solver2::main();
    else solver3::main();
	return 0;
}
/*

*/
