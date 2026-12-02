#include <algorithm>
#include <cstdio>
#include <ctime>
#include <iostream>
#include <random>
#include <utility>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define view(x) cout << #x " = " << x << '\n'
#define file(x) freopen(#x ".in", "r", stdin), freopen(#x ".out", "w", stdout)
const int C = 1e5 + 5, V = C * 24;
const int dx[] = {0, -1, 0, 1};
const int dy[] = {-1, 0, 1, 0};

int n, m, c;

pii p[C];

mt19937_64 rnd(time(0));

const int mod=19260817;
struct HashTable{
    pii val[V];
    int cnt[V],nxt[V];
    int head[mod],len;
    int rem[V];
    int F(pii x){
        static const ull s1=rnd(),s2=rnd(),s3=rnd();
        ull t=x.fi;
        t+=s1;
        t=(t^t>>30)*s2;
        t=(t^t>>27)*s3;
        
        return (t^x.se)%mod;
    }
    void Insert(pii x,int y=1){
        int p=F(x);
        for(int i=head[p];i;i=nxt[i])
            if(val[i]==x){
                cnt[i]=y;
                return;
            }
        val[++len]=x;
        cnt[len]=y;
        nxt[len]=head[p];
        head[p]=len;
        rem[++rem[0]]=p;
    }
    int Query(pii x){
        int p=F(x);
        for(int i=head[p];i;i=nxt[i])
            if(val[i]==x)
                return cnt[i];
        return 0;
    }
    void Clear(){
        while(rem[0]){
            head[rem[rem[0]]]=0;
            rem[0]--;
        }
        len=0;
    }
}mp,id,id2;
int idx,idx2,vis2[C],col2;
pii rk[V];
bool tag[V];
bool Judge() {
    if (1LL * n * m - c <= 1) return 1;
    if (1LL * n * m - c > 2) return 0;
    rep(i, 1, n) rep(j, 1, m) if (!mp.Query(mkp(i,j))) {
        for (int k = 0, x, y; k < 4; ++k) {
            x = i + dx[k], y = j + dy[k];
            if (x < 1 || x > n || y < 1 || y > m)
                continue;
            if (!mp.Query(mkp(x,y)))
                return 1;
        }
        return 0;
    }
    return 0;
}

void Build(int bx, int by) {
    id2.Insert(mkp(bx,by),++idx2);
    rep(i, -2, 2) rep(j, -2, 2) {
        if (bx + i < 1 || bx + i > n || by + j < 1 || by + j > m)
            continue;
        pii t = mkp(bx + i, by + j);
        if (mp.Query(t)) continue;
        
        if(!id.Query(t)){
            id.Insert(t,++idx);
            rk[idx] = t;
        }
        if (abs(i) <= 1 && abs(j) <= 1)
            tag[id.Query(t)] = 1;
    }
}
int vis[V],col;

struct Edge {
    int to, nxt;
} e[V * 4];
int head[V], elen;
void Insert(int u, int v) {
    e[++elen] = (Edge){v, head[u]};
    head[u] = elen;
}

void dfs(int x, int y) {
    int u = id.Query(mkp(x,y));
    vis[u] = col;
    for (int i = 0, xx, yy, v; i < 4; ++i) {
        xx = x + dx[i], yy = y + dy[i];
        v = id.Query(mkp(xx, yy));
        if (!v) continue;
        // cout<<"("<<x<<", "<<y<<") - ";
        // cout<<"("<<xx<<", "<<yy<<")\n";
        Insert(u, v);
        if (vis[v]) continue;
        dfs(xx, yy);
    }
}

int fl[C];
void dfs2(int x, int y) {
    vis2[id2.Query(mkp(x,y))]=col2;
    for (int i = 0, xx, yy; i < 4; ++i) {
        xx = x + dx[i], yy = y + dy[i];
        int t = id2.Query(mkp(xx,yy));
        if (!t || vis2[t]) continue;
        dfs2(xx, yy);
    }
}

bool iscut[V];
int dfn[V], low[V], tim;
void Tarjan(int u, int prt) {
    iscut[u] = 0, dfn[u] = low[u] = ++tim;
    int son = 0;
    for (int i = head[u], v; i; i = e[i].nxt) {
        v = e[i].to;
        if (v == prt) continue;
        if (!dfn[v]) {
            ++son;
            Tarjan(v, u);
            if (prt && low[v] >= dfn[u]) iscut[u] = 1;
            low[u] = min(low[u], low[v]);
        }
        else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (!prt && son > 1)
        iscut[u] = 1;
}
void Solve() {
    cin >> n >> m >> c;
    rep(i, 1, c) {
        cin >> p[i].fi >> p[i].se;
        mp.Insert(p[i]);
    }
    sort(p + 1, p + c + 1);
    if (Judge()) return cout << "-1\n", void();
    rep(i, 1, c) Build(p[i].fi, p[i].se);
    rep(i, 1, idx) {
        if (!vis[i]) {
            ++col;
            dfs(rk[i].fi, rk[i].se);
        }
    }
    rep(i,1,c){
        if(vis2[id2.Query(p[i])]) continue;
        fl[++col2]=0;
        dfs2(p[i].fi,p[i].se);
    }
    rep(x,1,c){
        int bx=p[x].fi,by=p[x].se;
        rep(i, -1, 1) rep(j, -1, 1) {
            if (bx + i < 1 || bx + i > n || by + j < 1 || by + j > m) continue;
            pii t = mkp(bx + i, by + j);
            if (mp.Query(t)) continue;
            if(fl[vis2[id2.Query(p[x])]]==0)fl[vis2[id2.Query(p[x])]]=vis[id.Query(t)];
            else if(vis[id.Query(t)]!=fl[vis2[id2.Query(p[x])]])return cout<<"0\n", void();
        }
    }
    rep(i, 1, idx) {
        if(!dfn[i])Tarjan(i,0);
        if (tag[i] && iscut[i])
            return cout << "1\n", void();
    }
    if(n==1||m==1)return cout<<"1\n", void();
    cout << "2\n";
}
int main() {
    // file(a);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int T;
    cin >> T;
    while (T--) {
        Solve();
        rep(i, 1, idx) vis[i] = dfn[i] = tag[i] = head[i] = 0;
        rep(i,1,c)vis2[i]=0;
        mp.Clear(), id.Clear(), id2.Clear(), idx = tim = elen = col = idx2 = col2 = 0;
    }
    return 0;
}
/*
1
4 2 4
3 1
2 2
2 1
3 2
*/
