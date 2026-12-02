#include<bits/stdc++.h>
#define rep(i,x,y) for(int i=x;i<=y;i++)
#define dwn(i,x,y) for(int i=x;i>=y;i--)
#define ll long long
using namespace std;
template<typename T>inline void qr(T &x){
    x=0;int f=0;char s=getchar();
    while(!isdigit(s))f|=s=='-',s=getchar();
    while(isdigit(s))x=x*10+s-48,s=getchar();
    x=f?-x:x;
}
int cc=0,buf[31];
template<typename T>inline void qw(T x){
    if(x<0)putchar('-'),x=-x;
    do{buf[++cc]=int(x%10);x/=10;}while(x);
    while(cc)putchar(buf[cc--]+'0');
}
int n,m,st,ed,k; 
namespace Case1{
    const int N=30;
    vector<pair<int,int> >e[N];
    bool v[N],vis[N];
    int tp;ll sta[(1<<20)+10];
    ll cost[N];
    void solve(){
        rep(i,1,m){
            int x,y;ll z;qr(x),qr(y),qr(z);
            e[x].push_back(make_pair(y,i));
            cost[i]=z;
        }
        int lim=(1<<m)-1;
        queue<int>q;
        rep(i,0,lim){
            ll sum=0;
            rep(j,1,m){
                if(i>>(j-1)&1)v[j]=1,sum+=cost[j];
                else v[j]=0;
            }
            memset(vis,0,sizeof(vis));
            q.push(st);vis[st]=1;
            while(q.size()){
                int x=q.front();q.pop();
                for(auto &[y,id]:e[x]){
                    if(!v[id]&&!vis[y]){
                        vis[y]=1;
                        q.push(y);
                    }
                }
            }
            if(!vis[ed])sta[++tp]=sum;
        }
        sort(sta+1,sta+tp+1);
        rep(i,1,min(k,tp))qw(sta[i]),puts("");
        if(tp<k)puts("-1");
    }
}
namespace Case2{
    const int N=5e5+10;
    ll a[N][2];
    struct node1{
        ll x,y;
    }b[N];
    struct node{
        ll cost;int pos,t;
        node(ll _cost=0,int _pos=0,int _t=0):cost(_cost),pos(_pos),t(_t){}
        bool operator<(const node &k)const{
            return cost>k.cost;
        }
    };
    bool cmp(const node1 &p1,const node1 &p2){
        return p1.x<p2.x;
    }
    void solve(){
        rep(i,1,m){
            int x,y;ll z;qr(x),qr(y),qr(z);
            if(x==st){
                if(!a[y][0])a[y][0]=z;
                else a[y][1]=z;
            }
            if(y==ed){
                if(!a[x][0])a[x][0]=z;
                else a[x][1]=z;
            }
        }
        if(m!=2*n-4)while(1);
        int nn=0;
        rep(i,1,n)if(i!=st&&i!=ed){
            nn++;
            a[nn][0]=a[i][0];
            a[nn][1]=a[i][1];
        }
        n=nn;
        ll sum=0;
        rep(i,1,n){
            ll x=a[i][0],y=a[i][1];
            if(x>y)swap(x,y);
            sum+=x;
            a[i][0]=y-x,a[i][1]=x;
        }
        rep(i,1,n){
            b[i].x=a[i][0];
            b[i].y=a[i][1];
        }
        sort(b+1,b+n+1,cmp);
        rep(i,1,n){
            a[i][0]=b[i].x;
            a[i][1]=b[i].y;
        }
        qw(sum);puts("");
        k--;
        priority_queue<node>q;q.push(node(sum+a[1][0],1,0));
        while(k&&q.size()){
            k--;
            node now=q.top();q.pop();
            node nxt;
            qw(now.cost);puts("");
            if(!now.t&&now.pos<n){
                nxt.cost=now.cost-a[now.pos][0]+a[now.pos+1][0];
                nxt.pos=now.pos+1;
                nxt.t=0;
                q.push(nxt);
            }
            if(!now.t){
                nxt.cost=now.cost+a[now.pos][1];
                nxt.pos=now.pos;
                nxt.t=1;
                q.push(nxt);
            }
            if(now.pos<n){
                nxt.cost=now.cost+a[now.pos+1][0];
                nxt.pos=now.pos+1;
                nxt.t=0;
                q.push(nxt);
            }
        }
        if(k)puts("-1");
    }
}
namespace Case3{
    const int N=60,M=1510;
    const ll inf=1e12;
    struct graph{
        int tot=1,hd[N],cur[N],ver[M<<1],nxt[M<<1],h[M<<1];
        ll w[M<<1];
        bool in[M],v[N];
        int st,ed;
        void add(int x,int y,int z){
            tot++;
            ver[tot]=y;w[tot]=(ll)z;
            nxt[tot]=hd[x];
            hd[x]=tot;
        }
        void link(int x,int y,int z){
            add(x,y,z),add(y,x,0);
        }
        bool bt_h(){
            memset(h,0,sizeof(h));h[st]=1;
            queue<int>q;q.push(st);
            while(q.size()){
                int x=q.front();q.pop();
                for(int i=hd[x];i;i=nxt[i]){
                    int y=ver[i];
                    if(w[i]&&!h[y]){
                        h[y]=h[x]+1;
                        q.push(y);
                    }
                }
            }
            return h[ed]!=0;
        }
        ll findflow(int x,ll f){
            if(x==ed)return f;
            ll res=f,tt;
            for(int &i=cur[x];i;i=nxt[i]){
                int y=ver[i];
                if(w[i]&&h[y]==h[x]+1){
                    tt=findflow(y,min(res,w[i]));
                    w[i]-=tt,w[i^1]+=tt;
                    res-=tt;if(!res)break;
                }
            }
            if(res==f)h[x]=0;
            return f-res;
        }
        ll dinic(){
            if(st==ed)return (ll)1e18;
            ll ret=0;
            while(bt_h()){
                memcpy(cur,hd,sizeof(cur));
                ret+=findflow(st,(ll)(1e18));
            }
            memset(in,0,sizeof(in));
            memset(v,0,sizeof(v));v[st]=1;
            queue<int>q;q.push(st);
            while(q.size()){
                int x=q.front();q.pop();
                for(int i=hd[x];i;i=nxt[i]){
                    int y=ver[i];
                    if(w[i]&&!v[y]){
                        v[y]=1;
                        q.push(y);
                    }
                }
            }
            rep(i,1,m){
                int x=ver[i<<1|1],y=ver[i<<1];
                if(v[x]&&!v[y])in[i]=1;
            }
            return ret;
        }
    }G,GG,GGG;
    bool bk1[N],bk2[N];
    struct qnode{
        bool must[M],ban[M];
        ll cost;int id;
        qnode(){
            memset(must,0,sizeof(must));
            memset(ban,0,sizeof(ban));
            cost=0;id=0;
        }
        bool operator<(const qnode &k)const{
            return cost>k.cost;
        }
        void getsmaller(){
            GG=G;
            cost=0;
            rep(i,1,m){
                if(ban[i])GG.w[i<<1]=inf;
                if(must[i])cost+=GG.w[i<<1],GG.w[i<<1]=0;
            }
            cost+=GG.dinic();
            if(cost>=inf){id=-1;return;}
            ll mn=(ll)1e8;id=-1;
            memset(bk1,0,sizeof(bk1));
            memset(bk2,0,sizeof(bk2));
            rep(i,1,m){
                if(must[i]||ban[i])continue;
                if(GG.in[i]){
                    if(!bk1[GG.ver[i<<1|1]]){
                        bk1[GG.ver[i<<1|1]]=1;
                        GGG=GG;GGG.st=GG.st,GGG.ed=GG.ver[i<<1|1];
                        ll tt=GGG.dinic();
                        if(mn>tt)mn=tt,id=i;
                    }
                    if(!bk2[GG.ver[i<<1]]){
                        bk2[GG.ver[i<<1]]=1;
                        GGG=GG;GGG.st=GG.ver[i<<1],GGG.ed=GG.ed;
                        ll tt=GGG.dinic();
                        if(mn>tt)mn=tt,id=i;
                    }
                }
                else if(G.w[i<<1]<mn)mn=G.w[i<<1],id=i;
            }
            cost+=mn;
        }
    };
    void solve(){
        rep(i,1,m){
            int x,y,z;qr(x),qr(y),qr(z);
            G.link(x,y,z);
        }
        G.st=st,G.ed=ed;
        GG=G;
        qw(GG.dinic());puts("");
        k--;if(!k)return;
        qnode now,now1,now2;
        now.getsmaller();
        priority_queue<qnode>q;
        if(now.id!=-1)q.push(now);
        while(q.size()){
            now1=now2=now=q.top();q.pop();
            qw(now.cost);puts("");
            k--;if(!k)break;
            now1.ban[now.id]=1;
            now1.getsmaller();
            if(now1.id!=-1)q.push(now1);

            now2.must[now.id]=1;
            now2.getsmaller();
            if(now2.id!=-1)q.push(now2);
        }
        if(k)puts("-1");
    }
}
void solve(){
    qr(n),qr(m),qr(st),qr(ed),qr(k);
    if(n<=10&&m<=20&&k<=1000000)Case1::solve();
    else if(!(n<=50&&m<=1500&&k<=100))Case2::solve();
    else Case3::solve();
}
int main(){
    // freopen("in.in","r",stdin);
    // freopen("out.out","w",stdout);
    int tt;tt=1;
    while(tt--)solve();
    return 0;
}

