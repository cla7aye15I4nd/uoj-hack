//
// Created by Rek on 2026/11/5.
//
#include <bits/stdc++.h>
#define repu(e, u) for (int e = head[u]; e; e = nxt[e])
#define rep(i,a,b) for (int i = a;i <= b;++i)
#define rep1(i,b,a) for(int i = b;i >= a;--i)
using namespace std;
using ll = long long;
using pii = pair<int,int>;
struct Node {
    int idx,jump,time;
};
const int N = 3e4 + 5;
int n,m;
int head[N],nxt[N],to[N],cnt;
queue<Node> que;
bitset<N> vis[N];
void add(int idx,int jump) {
    nxt[++cnt] = head[idx];to[cnt] = jump;head[idx] = cnt;
}
void trigger(int idx,int time) {
    for (int e = head[idx],jump;e;e = nxt[e]) {
        jump = to[e];
        if (!vis[idx].test(jump)) {
            vis[idx].set(jump);
            que.push({idx,jump,time});
        }
    }
    head[idx] = 0;
}
void extend(int idx,int jump,int time) {
    trigger(idx,time);
    if (!vis[idx].test(jump)) {
        vis[idx].set(jump);que.push({idx,jump,time});
    }
}
int bfs(int s,int t) {
    if (s == t) return 0;
    rep(i,0,n) vis[i].reset();
    trigger(s,0);
    while (que.size()) {
        Node cur = que.front();que.pop();
        auto [idx,jump,time] = cur;
        if (idx - jump == t || idx + jump == t) return time + 1;
        if (idx - jump >= 0) extend(idx - jump,jump,time + 1);
        if (idx + jump < n) extend(idx + jump,jump,time + 1);
    }
    return -1;
}
void solve() {
    cin >> n >> m;
    int s,sjump,t,tjump;cin >> s >> sjump >> t >> tjump;
    add(s,sjump);add(t,tjump);
    for (int i = 2,idx,jump;i < m;i++) {
        cin >> idx >> jump; add(idx,jump);
    }
    cout << bfs(s,t) << "\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;

}
