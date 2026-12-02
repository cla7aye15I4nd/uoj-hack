//https://uoj.ac/problem/127
#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5;
int Check[MAXN][2];

struct DSU{
  vector<int> father;//表示元 数组下标表示元素 值表示所在集合的代表元
  vector<int> sz;//表示集合大小
  
  explicit DSU(int n):father(n),sz(n,1){//注意 0 based!!!
    iota(father.begin(),father.end(),0);
  }

  int find(int x){//找到x元素所在集合的代表元
    if(father[x]!=x)//所在集合代表元不是自己
      father[x]=find(father[x]);//路径压缩 使得同一集合的元素的代表元相同
    //father x= x 即所在元素的代表元是自己 不用动
    return father[x];
  }

  bool Same(int x,int y){//查看x元素 y元素是否在同一集合中
    return find(x)==find(y);//先路径压缩 再查找
  }

    
  bool merge(int x,int y){
    int fx=find(x),fy=find(y);
    //把x y元素合并到一个集合中
    if(fx==fy)  return false;//已经在同一集合中
    if(sz[fx]>sz[fy]) swap(fx,fy);
    father[fx]=fy;
    sz[fy]+=sz[fx];
    return true;
  }
};

int main(){
  ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
  int t; cin>>t;
  while(t--){
    int op=0,cnt=0,n; cin>>n; 
    unordered_map<int,int> mp;  mp.reserve(2 * n),mp.max_load_factor(0.7);

    DSU dsu((n<<1)+1);//1 base
    while(n--){
      int x,y,e; cin>>x>>y>>e;
      auto [itx, inserted_x] = mp.emplace(x, cnt);
      if (inserted_x) ++cnt;
      auto [ity, inserted_y] = mp.emplace(y, cnt);
      if (inserted_y) ++cnt;
      int new_x = itx->second,new_y = ity->second;//离散化
      if(!e) {Check[op][0]=new_x,Check[op++][1]=new_y; continue;}
      dsu.merge(new_x,new_y);
    }
    bool ans=1;
    for(int i=0;i<op;++i)
      if(dsu.Same(Check[i][0],Check[i][1])){ans=0; break;}
    cout<<(ans?"YES":"NO")<<'\n';
  }
  return 0;
}
