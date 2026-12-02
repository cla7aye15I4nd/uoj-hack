#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
#include<algorithm>
using namespace std;
/* UOJ79 一般图最大匹配 (blossom, O(V^3))  n<=500 m<=124750
   output: first line = matching size; second line = partner of each vertex (0 if none). */
static const int MAXN = 505;
static int n, m;
static vector<int> g[MAXN];
static int match_[MAXN], p[MAXN], base_[MAXN];
static bool used[MAXN], blossom[MAXN];

static int lca(int a, int b){
    static bool seen[MAXN];
    memset(seen, 0, sizeof(seen));
    for(;;){
        a = base_[a];
        seen[a] = true;
        if(match_[a] == -1) break;
        a = p[match_[a]];
    }
    for(;;){
        b = base_[b];
        if(seen[b]) return b;
        b = p[match_[b]];
    }
}
static void markPath(int v, int b, int child){
    while(base_[v] != b){
        blossom[base_[v]] = blossom[base_[match_[v]]] = true;
        p[v] = child;
        child = match_[v];
        v = p[match_[v]];
    }
}
static int findPath(int root){
    memset(used, 0, sizeof(used));
    memset(p, -1, sizeof(p));
    for(int i = 0; i < n; i++) base_[i] = i;
    queue<int> q; q.push(root); used[root] = true;
    while(!q.empty()){
        int v = q.front(); q.pop();
        for(size_t i = 0; i < g[v].size(); i++){
            int to = g[v][i];
            if(base_[v] == base_[to] || match_[v] == to) continue;
            if(to == root || (match_[to] != -1 && p[match_[to]] != -1)){
                int curbase = lca(v, to);
                memset(blossom, 0, sizeof(blossom));
                markPath(v, curbase, to);
                markPath(to, curbase, v);
                for(int i2 = 0; i2 < n; i2++)
                    if(blossom[base_[i2]]){
                        base_[i2] = curbase;
                        if(!used[i2]){ used[i2] = true; q.push(i2); }
                    }
            } else if(p[to] == -1){
                p[to] = v;
                if(match_[to] == -1) return to;
                int nxt = match_[to];
                used[nxt] = true;
                q.push(nxt);
            }
        }
    }
    return -1;
}
int main(){
    if(scanf("%d %d", &n, &m) != 2) return 0;
    for(int i = 0; i < m; i++){
        int a, b; scanf("%d %d", &a, &b); --a; --b;
        g[a].push_back(b); g[b].push_back(a);
    }
    memset(match_, -1, sizeof(match_));
    for(int i = 0; i < n; i++)
        if(match_[i] == -1){
            int v = findPath(i);
            while(v != -1){
                int pv = p[v], ppv = match_[pv];
                match_[v] = pv; match_[pv] = v;
                v = ppv;
            }
        }
    int cnt = 0;
    for(int i = 0; i < n; i++) if(match_[i] != -1) cnt++;
    printf("%d\n", cnt / 2);
    for(int i = 0; i < n; i++)
        printf("%d%c", match_[i] == -1 ? 0 : match_[i] + 1, i + 1 == n ? '\n' : ' ');
    return 0;
}

