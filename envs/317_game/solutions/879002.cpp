#include<bits/stdc++.h>
using namespace std;
int n,d,m,xx[100100],yy[100100],pl[15],cd;
char s[51000],ans[51000],a[100100],b[100100];
bool ins[101000],ok;
vector<int> edge[101000];
void add(int x,int y){
  edge[x].push_back(y);
}
int dfn[101000],low[101000],col[101000],cntscc,tot;
stack<int> stk;
void tarjan(int x){
  if(!ok) return;
  dfn[x]=low[x]=++tot;
  ins[x]=1;
  stk.push(x);
  for(auto y : edge[x]){
    if(!dfn[y]){
      tarjan(y);
      low[x]=low[x]<low[y]?low[x]:low[y];
    }
    else if(ins[y]) low[x]=low[x]<dfn[y]?low[x]:dfn[y];
  }
  if(low[x]==dfn[x]){
    cntscc++;
    while(1){
      int now=stk.top();
      stk.pop();
      col[now]=cntscc;
      if(col[now]==col[now^1]){
        ok=0;
        return;
      }
      ins[now]=0;
      if(now==x) break;
    }
  }
}
inline char c1(char x){
  if(x=='a') return 'B';
  return 'A';
}
inline char c2(char x){
  if(x=='c') return 'B';
  return 'C';
}
inline int gt(int x,char y){
  if(y==c1(s[x])) return x<<1;
  if(y==c2(s[x])) return x<<1|1;
  return -1;
}
inline void solve(){
  for(int i=0;i<2*n;i++){
    edge[i].clear();
    dfn[i]=low[i]=ins[i]=col[i]=0;
  }
  tot=cntscc=0;
  while(!stk.empty()) stk.pop();
  for(int i=1;i<=m;i++){
    int x=gt(xx[i],a[i]),y=gt(yy[i],b[i]);
    if(x==-1) continue;
    if(y==-1) add(x,x^1);
    else {
      add(x,y);
      add(y^1,x^1);
    }
  }
  ok=1;
  for(int i=0;i<n<<1;i++)
    if(!dfn[i]) tarjan(i);
  if(!ok) return;
  for(int i=0;i<n;i++)
    ans[i]=col[i<<1]<col[i<<1|1]?c1(s[i]):c2(s[i]);
  ans[n]='\0';
  if(ok){
    printf("%s\n",ans);
    exit(0);
  }
}
int main(){
  scanf("%d%d",&n,&d);
  scanf("%s",s);
  for(int i=0;i<n;i++)
    if(s[i]=='x') pl[++cd]=i;
  scanf("%d",&m);
  for(int i=1;i<=m;i++){
    scanf("%d %c %d %c",&xx[i],&a[i],&yy[i],&b[i]);
    xx[i]--;yy[i]--;
  }  
  double ck=clock()*1./CLOCKS_PER_SEC;
  for(int S=0;S<(1<<d)&&(clock()*1./CLOCKS_PER_SEC-ck<1.6);++S){
    for(int i=1;i<=d;i++)
      s[pl[i]]=rand()%3+'a';
    solve();
  }
  printf("-1\n");
  return 0;
}
