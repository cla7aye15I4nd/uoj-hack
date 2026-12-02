#include<bits/stdc++.h>
using namespace std;

mt19937 rd((unsigned long long)(new char));
const int N = 1005;
int n, m;
vector<int> G[N];
int fa[N], match[N], root[N], vis[N], label[N], lca_time, cnt;
queue<int> q;

void augment(int u) {
    while(u != -1) {
        int fu = fa[u];
        int next_u = match[fu];
        match[u] = fu;
        match[fu] = u;
        u = next_u;
    }
}
int lca(int u, int v) {
    lca_time++; u = root[u]; v = root[v];
    while(vis[u] != lca_time) {
        if(u != -1) {
            vis[u] = lca_time;
            u = match[u]==-1 ? -1 : (fa[match[u]]==-1 ? -1 : root[fa[match[u]]]);
        }
        if(v != -1) swap(u, v);
    }
    return u;
}
void blossom(int u, int v, int r) {
    while(root[u] != r) {
        fa[u] = v;
        v = match[u];
        if(label[v] == 1) {
            label[v] = 0;
            q.push(v);
        }
        root[u] = root[v] = r;
        u = fa[v];
    }
}

void bfs(int st) {
    fill(label+1, label+n+1, -1);
    for(int i = 1; i <= n; i++) root[i] = i;

    while(!q.empty()) q.pop();
    q.push(st); label[st] = 0;

    while(!q.empty()) {
        int u = q.front(); q.pop();

        for(int v : G[u]) {
            if(label[v] == -1) {
                fa[v] = u;
                label[v] = 1;
                if(match[v] == -1) {
                    augment(v);
                    return;
                }
                label[match[v]] = 0;
                q.push(match[v]);
            }
            else if(label[v] == 0 && root[u] != root[v]) {
                int r = lca(u, v);
                blossom(u, v, r);
                blossom(v, u, r);
            }
        }
    }
}

void solve() {
    memset(match, -1, sizeof match);
    memset(fa, -1, sizeof fa);

    vector<int> order(n+1);
    for(int i = 1; i <= n; i++) order[i] = i;
    shuffle(order.begin(), order.end(), rd);

    for(int u : order) {
        if(match[u] != -1) continue;
        for(int v : G[u]) if(match[v] == -1) {
            match[v] = u;
            match[u] = v;
            break;
        }
    }

    for(int i = 1; i <= n; i++)
        if(match[i] == -1) bfs(i);

    for(int i = 1; i <= n; i++) cnt += (match[i] != -1);
    printf("%d\n", cnt/2);
    for(int i = 1; i <= n; i++) printf("%d%c", (match[i]==-1 ? 0 : match[i]), " \n"[i==n]);
}

int main() {
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= m; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        G[u].push_back(v);
        G[v].push_back(u);
    }

    solve();

    return 0;
}
