#include <bits/stdc++.h>
#define llong long long
#define N 100005
using namespace std;

#define bs (1<<20)
char buf[bs], *p1, *p2;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,bs,stdin),p1==p2)?EOF:*p1++)
template<typename T>
inline void read(T& x){
    x = 0; int w = 1;
    char ch = gc();
    while(ch < '0' || ch > '9'){
        if(ch == '-') w = -w;
        ch = gc();
    }
    while(ch >= '0' && ch <= '9')
        x = (x<<3)+(x<<1)+(ch^48), ch = gc();
    x *= w;
}
template<typename T, typename ...Args>
inline void read(T& x, Args& ...y){
    return read(x), read(y...);
}

int n, m;
int col[N];
vector<pair<int, int>> G[N];
int a[N], b[N], siz[N], tsiz[N], dep[N], ans[N], pcnt;

inline pair<int, int> dfs1(int u, int fa = 0, int dis = 0){
    pair<int, int> res;
    if(col[u]) res = make_pair(dis, u);
    else       res = make_pair(-1e9-7, -1e9-7);
    for(auto tmp : G[u]){
        int v = tmp.first, w = tmp.second;
        if(v == fa) continue;
        res = max(res, dfs1(v, u, dis+w));
    }
    return res;
}
inline bool dfs2(int u, int fa, int dest, int dist){
    if(u == dest) return true;
    for(auto tmp : G[u]){
        int v = tmp.first, w = tmp.second;
        if(v == fa) continue;
        if(!dfs2(v, u, dest, dist-w)) continue;
        ++pcnt, a[pcnt] = u, b[pcnt] = dist;
        return true;
    }
    return false;
}
inline void dfs3(int u, int fa, int tar, int dis = 0){
    siz[u] = col[u];
    dep[u] = col[u] ? 0 : -1e9-7;
    tsiz[u] = (dis==tar)&&col[u];
    for(auto tmp : G[u]){
        int v = tmp.first, w = tmp.second;
        if(v == fa) continue;
        dfs3(v, u, tar, dis+w);
        dep[u] = max(dep[u], dep[v]+w);
        siz[u] += siz[v], tsiz[u] += tsiz[v];
    }
    return;
}
inline void dfs4(int u, int fa, int ss, int delta){
    if(!siz[u]) return;
    if(!col[u]) ans[u] = siz[u]+(tsiz[u]==ss)*delta;
    for(auto tmp : G[u]){
        int v = tmp.first;
        if(v == fa) continue;
        dfs4(v, u, ss, delta);
    }
    return;
}

int main(){
    read(n, m);
    for(int i = 1, x; i <= m; ++i)
        read(x), col[x] = true, ans[x] = -1;
    for(int i = 1; i < n; ++i){
        int u, v, w; read(u, v, w);
        G[u].emplace_back(v, w);
        G[v].emplace_back(u, w);
    }
    int u, v, w;
    u = dfs1(1).second;
    tie(w, v) = dfs1(u);
    a[++pcnt] = u;
    dfs2(v, 0, u, w);
    int mid = 1;
    while(b[mid]*2 < w) ++mid;
    if(b[mid]*2 == w){
        int d = b[mid], cnt = 0, sid = col[a[mid]];
        mid = a[mid];
        if(!col[mid]) ans[mid] = m;
        dfs3(mid, 0, d);
        for(auto now : G[mid]){
            if(dep[now.first] == d-now.second) ++cnt;
            else sid += siz[now.first];
        }
        for(auto now : G[mid]){
            int u = now.first;
            dfs4(u, mid, tsiz[u], ((cnt==2)&&(dep[now.first] == d-now.second)) ? (m-siz[u]-sid) : 0);
        }
    }
    else{
        int d1 = b[mid-1], d2 = w-b[mid];
        int mid1 = a[mid-1], mid2 = a[mid];
        dfs3(mid1, mid2, d1), dfs3(mid2, mid1, d2);
        dfs4(mid1, mid2, tsiz[mid1], m-siz[mid1]);
        dfs4(mid2, mid1, tsiz[mid2], m-siz[mid2]);
    }
    sort(ans+1, ans+n+1, greater<int>());
    int cnt = 1;
    while(ans[cnt] == ans[1]) ++cnt;
    printf("%d %d", ans[1], cnt-1);
    return 0; 
}

