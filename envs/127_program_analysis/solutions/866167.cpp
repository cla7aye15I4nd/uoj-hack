#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int T,n,cnt,fa[N<<1],flg=1;
map<int,int> id;
struct node {int x,y,e;};
vector<node> t1,t2;
int find(int x) {
    if(fa[x]==x) return x;
    return fa[x]=find(fa[x]);
}
int main() {
    for(cin>>T;T;T--) {
        cin>>n;
        for(int i=1;i<=n*2;i++) fa[i]=i;
        flg=1; cnt=0; id.clear(); t1.clear(); t2.clear();
        for(int i=1,x,y,e;i<=n;i++) {
            cin>>x>>y>>e;
            if(id[x]==0) id[x]=(++cnt);
            if(id[y]==0) id[y]=(++cnt);
            if(e) t1.push_back({x,y,e});
            else t2.push_back({x,y,e});
        }
        for(node k:t1) fa[find(id[k.x])]=find(id[k.y]);
        for(node k:t2) if(find(id[k.x])==find(id[k.y])) flg=0;
        if(flg) cout<<"YES\n";
        else cout<<"NO\n";
    }
    return 0;
}
