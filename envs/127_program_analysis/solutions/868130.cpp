#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>
#include<cstring>
#define ll long long
using namespace std;
const int N=200005;
int a[N],b[N],c[N];
int f[N];
const int MOD=998244353;



int find(int x) {
    if (x!=f[x]) return f[x]=find(f[x]);
    return x;
}


void solve() {
    int n;
    cin>>n;
    vector<int> v;
    for (int i=1;i<=N-1;i++)f[i]=i;
    for (int i=1;i<=n;i++) {
        //f[i]=i;
        cin>>a[i]>>b[i]>>c[i];
        v.push_back(a[i]);
        v.push_back(b[i]);
    }
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end());
    for (int i=1;i<=n;i++) {
        a[i]=lower_bound(v.begin(),v.end(),a[i])-v.begin()+1;
        b[i]=lower_bound(v.begin(),v.end(),b[i])-v.begin()+1;
    }
    for (int i=1;i<=n;i++) {
        if (c[i]==1) {
            int x=min(a[i],b[i]);
            int y=max(a[i],b[i]);
            f[find(y)]=find(x);
        }
    }
    bool flag=true;
    for (int i=1;i<=n;i++) {
        if (c[i]==0) {
            int x=min(a[i],b[i]);
            int y=max(a[i],b[i]);
            if (find(x)==find(y)) {
                flag=false;
                break;
            }
        }
    }
    if (flag) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;

}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    //t=1;
    while (t--) {
        solve();

    }




    return 0;
}
