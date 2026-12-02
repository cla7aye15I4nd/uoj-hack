#include<bits/stdc++.h>
using namespace std;
const int N = 200010;

int fa[N];
struct Node{
    int x,y,e;
}q[N];

int find(int x){
    if(fa[x]!=x) fa[x]=find(fa[x]);
    return fa[x];
}

void unite(int x,int y){
    x=find(x);
    y=find(y);
    if(x!=y) fa[y]=x;
}

void solve(){
    int n;
    cin>>n;
    vector<int> num;
    for(int i=1;i<=n;i++){
        cin>>q[i].x>>q[i].y>>q[i].e;
        num.push_back(q[i].x);
        num.push_back(q[i].y);
    }
    //离散化
    sort(num.begin(),num.end());
    num.erase(unique(num.begin(),num.end()),num.end());
    auto getid=[&](int v){
        return lower_bound(num.begin(),num.end(),v)-num.begin()+1;
    };
    //初始化并查集
    int sz=num.size();
    for(int i=1;i<=sz;i++) fa[i]=i;
    //先处理所有相等 e=1
    for(int i=1;i<=n;i++){
        if(q[i].e==1){
            int u=getid(q[i].x);
            int v=getid(q[i].y);
            unite(u,v);
        }
    }
    //校验不等约束 e=0
    bool ok=true;
    for(int i=1;i<=n;i++){
        if(q[i].e==0){
            int u=getid(q[i].x);
            int v=getid(q[i].y);
            if(find(u)==find(v)){
                ok=false;
                break;
            }
        }
    }
    if(ok) cout<<"YES\n";
    else cout<<"NO\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--) solve();
    return 0;
}
