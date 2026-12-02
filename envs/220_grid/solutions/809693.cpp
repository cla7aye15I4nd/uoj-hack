#include<bits/stdc++.h>
using namespace std;
const int N=1310009,M=5210009;
int T,n,m,p,q,nn,mm,nw,fl,tot,b[N],c[N],d[N],f[N],h[N],low[N],dfn[N],ver[M],nxt[M],u[N],v[N],uu[N],vv[N];
map<int,int> a[N],g[N];
map<int,int>::iterator it;
int ff(int x){
    if(f[x]==x)return x;
    else return f[x]=ff(f[x]);
}
void dfs(int x,int fa,int rt){
    if(fl)return;
    int tt=0;
    dfn[x]=++tot;
    low[x]=tot;
    for(int i=h[x];i;i=nxt[i]){
        if(ver[i]==fa)continue;
        if(!dfn[ver[i]]){
            dfs(ver[i],x,rt);
            low[x]=min(low[x],low[ver[i]]);
            if(low[ver[i]]>=dfn[x])tt++;
        }
        else low[x]=min(low[x],dfn[ver[i]]);
    }
    if(x!=rt&&tt)fl=1;
    if(x==rt&&tt>=2)fl=1;
}
int add(int x,int y){
    if(a[x][y])return a[x][y];
    a[x][y]=++p;
    g[y][x]=p;
    f[p]=p;
    b[p]=0;
    dfn[p]=0;
    c[p]=x;
    d[p]=y;
    h[p]=0;
    return p;
}
void adde(int x,int y){
    f[ff(x)]=ff(y);
    tot++;
    nxt[tot]=h[x];
    ver[tot]=y;
    h[x]=tot;
    tot++;
    nxt[tot]=h[y];
    ver[tot]=x;
    h[y]=tot;
}
void solve(){
    for(int i=1;i<=q;i++){
        scanf("%d%d",u+i,v+i);
        uu[i]=u[i];
        uu[i+q]=max(1,u[i]-1);
        uu[i+q*2]=min(n,u[i]+1);
        uu[i+q*3]=max(1,u[i]-2);
        uu[i+q*4]=min(n,u[i]+2);
        vv[i]=v[i];
        vv[i+q]=max(1,v[i]-1);
        vv[i+q*2]=min(m,v[i]+1);
        vv[i+q*3]=max(1,v[i]-2);
        vv[i+q*4]=min(m,v[i]+2);
    }
    uu[q*5+1]=min(1,n);
    uu[q*5+2]=min(2,n);
    uu[q*5+3]=min(3,n);
    uu[q*5+4]=max(1,n);
    uu[q*5+5]=max(1,n-1);
    uu[q*5+6]=max(1,n-2);
    vv[q*5+1]=min(1,m);
    vv[q*5+2]=min(2,m);
    vv[q*5+3]=min(3,m);
    vv[q*5+4]=max(1,m);
    vv[q*5+5]=max(1,m-1);
    vv[q*5+6]=max(1,m-2);
    sort(uu+1,uu+q*5+7);
    nn=unique(uu+1,uu+q*5+7)-uu-1;
    sort(vv+1,vv+q*5+7);
    mm=unique(vv+1,vv+q*5+7)-vv-1;
    for(int i=1;i<=nn;i++){
        map<int,int>().swap(a[i]);
    }
    for(int i=1;i<=mm;i++){
        map<int,int>().swap(g[i]);
    }
    p=0;
    for(int i=1;i<=nn;i++)add(i,1),add(i,mm);
    for(int i=1;i<=mm;i++)add(1,i),add(nn,i);
    for(int i=1;i<=3&&i<=nn;i++){
        for(int j=1;j<=3&&j<=mm;j++){
            add(i,j);
            add(nn-i+1,j);
            add(i,mm-j+1);
            add(nn-i+1,mm-j+1);
        }
    }
    for(int i=1;i<=q;i++){
        u[i]=lower_bound(uu+1,uu+nn+1,u[i])-uu;
        v[i]=lower_bound(vv+1,vv+mm+1,v[i])-vv;
        b[add(u[i],v[i])]=1;
        if(u[i]>1)add(u[i]-1,v[i]);
        if(u[i]<nn)add(u[i]+1,v[i]);
        if(v[i]>1)add(u[i],v[i]-1);
        if(v[i]<mm)add(u[i],v[i]+1);
        if(v[i]>2)add(u[i],v[i]-2);
        if(v[i]<mm-1)add(u[i],v[i]+2);
        if(u[i]>1&&v[i]>1)add(u[i]-1,v[i]-1);
        if(u[i]>1&&v[i]<mm)add(u[i]-1,v[i]+1);
        if(u[i]<nn&&v[i]>1)add(u[i]+1,v[i]-1);
        if(u[i]<nn&&v[i]<mm)add(u[i]+1,v[i]+1);
        if(u[i]>2)add(u[i]-2,v[i]);
        if(u[i]<nn-1)add(u[i]+2,v[i]);
    }
    tot=0;
    for(int i=1;i<=p;i++){
        if(b[i])continue;
        it=a[c[i]].upper_bound(d[i]);
        if(it!=a[c[i]].end()){
            if(!b[it->second])adde(i,it->second);
        }
        it=g[d[i]].upper_bound(c[i]);
        if(it!=g[d[i]].end()){
            if(!b[it->second])adde(i,it->second);
        }
    }
    fl=0;nw=0;
    for(int i=1;i<=p;i++){
        if(b[i])continue;
        if(!nw)nw=i;
        if(ff(i)!=ff(nw))fl=1;
    }
    if(fl){
        puts("0");
        return;
    }
    if(1ll*n*m-q<=2){
        puts("-1");
        return;
    }
    tot=0;
    for(int i=1;i<=p;i++){
        if(!b[i]&&!dfn[i])dfs(i,0,i);
    }
    if(fl)puts("1");
    else puts("2");
}
int main(){
//    freopen("grid.in","r",stdin);
//    freopen("grid.out","w",stdout);
    scanf("%d",&T);
    while(T--){
        scanf("%d%d%d",&n,&m,&q);
        if(n==1||m==1){
            solve();
            continue;
        }
        for(int i=1;i<=q;i++){
            scanf("%d%d",u+i,v+i);
            uu[i]=u[i];
            uu[i+q]=max(1,u[i]-1);
            uu[i+q*2]=min(n,u[i]+1);
            vv[i]=v[i];
            vv[i+q]=max(1,v[i]-1);
            vv[i+q*2]=min(m,v[i]+1);
        }
        uu[q*3+1]=min(1,n);
        uu[q*3+2]=min(2,n);
        uu[q*3+3]=min(3,n);
        uu[q*3+4]=max(1,n);
        uu[q*3+5]=max(1,n-1);
        uu[q*3+6]=max(1,n-2);
        vv[q*3+1]=min(1,m);
        vv[q*3+2]=min(2,m);
        vv[q*3+3]=min(3,m);
        vv[q*3+4]=max(1,m);
        vv[q*3+5]=max(1,m-1);
        vv[q*3+6]=max(1,m-2);
        sort(uu+1,uu+q*3+7);
        nn=unique(uu+1,uu+q*3+7)-uu-1;
        sort(vv+1,vv+q*3+7);
        mm=unique(vv+1,vv+q*3+7)-vv-1;
        for(int i=1;i<=nn;i++){
            map<int,int>().swap(a[i]);
        }
        for(int i=1;i<=mm;i++){
            map<int,int>().swap(g[i]);
        }
        p=0;
        // for(int i=1;i<=nn;i++)add(i,1),add(i,mm);
        // for(int i=1;i<=mm;i++)add(1,i),add(nn,i);
        for(int i=1;i<=3&&i<=nn;i++){
            for(int j=1;j<=3&&j<=mm;j++){
                add(i,j);
                add(nn-i+1,j);
                add(i,mm-j+1);
                add(nn-i+1,mm-j+1);
            }
        }
        for(int i=1;i<=q;i++){
            u[i]=lower_bound(uu+1,uu+nn+1,u[i])-uu;
            v[i]=lower_bound(vv+1,vv+mm+1,v[i])-vv;
            b[add(u[i],v[i])]=1;
            add(u[i],1);
            add(u[i],mm);
            add(1,v[i]);
            add(nn,v[i]);
            if(u[i]>1)add(u[i]-1,v[i]);
            if(u[i]<nn)add(u[i]+1,v[i]);
            if(v[i]>1)add(u[i],v[i]-1);
            if(v[i]<mm)add(u[i],v[i]+1);
            if(u[i]>1&&v[i]>1)add(u[i]-1,v[i]-1);
            if(u[i]>1&&v[i]<mm)add(u[i]-1,v[i]+1);
            if(u[i]<nn&&v[i]>1)add(u[i]+1,v[i]-1);
            if(u[i]<nn&&v[i]<mm)add(u[i]+1,v[i]+1);
        }
        tot=0;
        for(int i=1;i<=p;i++){
            if(b[i])continue;
            it=a[c[i]].upper_bound(d[i]);
            if(it!=a[c[i]].end()){
                if(!b[it->second])adde(i,it->second);
            }
            it=g[d[i]].upper_bound(c[i]);
            if(it!=g[d[i]].end()){
                if(!b[it->second])adde(i,it->second);
            }
        }
        fl=0;nw=0;
        for(int i=1;i<=p;i++){
            if(b[i])continue;
            if(!nw)nw=i;
            if(ff(i)!=ff(nw))fl=1;
        }
        if(fl){
            puts("0");
            continue;
        }
        if(1ll*n*m-q<=2){
            puts("-1");
            continue;
        }
        tot=0;
        for(int i=1;i<=p;i++){
            if(!b[i]&&!dfn[i])dfs(i,0,i);
        }
        if(fl)puts("1");
        else puts("2");
    }
    return 0;
}

