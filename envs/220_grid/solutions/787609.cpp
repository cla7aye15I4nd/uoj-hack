#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
using namespace std;
const int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};
int t,n,m,c,cnt,x[100005],y[100005],vx[2500005],vy[2500005],dfn[2500005],low[2500005],b[2500005],cc,d,cid;
bool vis[100005],type[2500005];
struct custom_hash{
  static uint64_t splitmix64(uint64_t x){
    x+=0x9e3779b97f4a7c15;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9;
    x=(x^(x>>27))*0x94d049bb133111eb;
    return x^(x>>31);
  }
  size_t operator()(uint64_t x)const{
    static const uint64_t FIXED_RANDOM=chrono::steady_clock::now().time_since_epoch().count();
    return splitmix64(x+FIXED_RANDOM);
  }
};
__gnu_pbds::gp_hash_table<long long,int,custom_hash>id;
vector<int>e[2500005];
void dfs(int pos,bool f,vector<int>e[]){
  int num=0;
  low[pos]=dfn[pos]=++d,b[pos]=cid;
  for(int i=0;i<e[pos].size();i++){
    if(!dfn[e[pos][i]])dfs(e[pos][i],0,e),low[pos]=min(low[pos],low[e[pos][i]]),num+=low[e[pos][i]]>=dfn[pos];
    else low[pos]=min(low[pos],dfn[e[pos][i]]);
  }
  if(num>f&&!type[pos])cc++;
}
int tarjan(int n,vector<int>e[]){
  for(int i=1;i<=n;i++)if(!dfn[i])cid++,dfs(i,1,e);
  return cc;
}
int main(){
  ios::sync_with_stdio(0),cin.tie(0),cin>>t;
  while(t--){
    cin>>n>>m>>c;
    for(int i=1;i<=c;i++)cin>>x[i]>>y[i],id[x[i]*2000000000ll+y[i]]=-i;
    for(int i=1;i<=c;i++){
      for(int j=-2;j<=2;j++){
        for(int k=-2;k<=2;k++){
          if(x[i]+j<1||x[i]+j>n||y[i]+k<1||y[i]+k>m)continue;
          long long v=(x[i]+j)*2000000000ll+y[i]+k;
          if(!id[v])id[v]=++cnt,vx[cnt]=x[i]+j,vy[cnt]=y[i]+k,type[cnt]=max(abs(j),abs(k))>=2;
          else if(id[v]>0&&max(abs(j),abs(k))<=1)type[id[v]]=0;
        }
      }
    }
    for(int i=1;i<=cnt;i++){
      for(int j=0;j<4;j++){
        int nx=vx[i]+dx[j],ny=vy[i]+dy[j],v=id[nx*2000000000ll+ny];
        if(v>=1)e[i].push_back(v);
      }
    }
    tarjan(cnt,e);
    for(int i=1;i<=c;i++){
      if(vis[i])continue;
      int cid=0;
      queue<int>q;
      q.push(i);
      while(!q.empty()){
        int now=q.front();
        q.pop();
        for(int j=0;j<4;j++){
          int nx=x[now]+dx[j],ny=y[now]+dy[j],v=id[nx*2000000000ll+ny];
          if(v>=1){
            if(!cid)cid=b[v];
            else if(cid!=b[v]){
              cout<<0<<'\n';
              goto tag;
            }
          }
          else if(v<0&&!vis[-v])q.push(-v),vis[-v]=1;
        }
      }
    }
    cout<<(cc?1:1ll*n*m-c<=2?-1:n==1||m==1?1:2)<<'\n';
    tag:for(int i=1;i<=cnt;i++)dfn[i]=low[i]=type[i]=0,e[i].clear();
    for(int i=1;i<=c;i++)vis[i]=0;
    cnt=cc=d=cid=0,id.clear();
  }
  return 0;
}
