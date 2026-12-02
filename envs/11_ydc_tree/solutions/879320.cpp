/* UOJ11 【UTR #1】ydc的大树
 * Tree, black/white nodes.  For black v let F(v) = black nodes at maximum
 * distance (friends).  Destroying white w makes v unhappy iff w lies on every
 * path from v to a friend, i.e. on the path v..L where L is the divergence
 * node of F(v) (rooted at v); and if F(v) spans >= 2 neighbour-directions of v,
 * no single w works => v can never be unhappy.
 *
 * F(v) in the child-direction c = the deepest black nodes of subtree(c)
 * (seen from c) => L = downM[c];  in the up-direction => L = upM[v].
 * Count the directions attaining the maximum via downH/upH, get the divergence
 * with downM/upM, add +1 on the path v..L with LCA + tree difference, then read
 * the maximum over white nodes.
 * All passes are O(n) (only the initial BFS touches the adjacency lists).
 */
#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

typedef long long ll;
static const ll NEG = -(1LL << 60);

static int n, m;
static vector<char> isBlack;
static vector<int> par, ord, dep;
static vector<ll> pw;
static vector<ll> downH, upH, diff, cv, b1v, b2v;
static vector<int> downM, upM, b1n, b2n, b1c1, b1c2, b2c1;
static vector<vector<int> > up;
static int LOGT;

static int lca(int a, int b) {
    if (dep[a] < dep[b]) { int t = a; a = b; b = t; }
    int d = dep[a] - dep[b];
    for (int k = 0; k <= LOGT; k++) if ((d >> k) & 1) a = up[k][a];
    if (a == b) return a;
    for (int k = LOGT; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    return up[0][a];
}

static void solveCore(int nn, int mm, const vector<char> &blk,
                      const vector<int> &eu, const vector<int> &ev, const vector<ll> &ew,
                      ll &ans1, int &ans2) {
    n = nn; m = mm; isBlack = blk;
    vector<vector<pair<int, ll> > > adj(n + 1);
    for (int i = 0; i < (int)eu.size(); i++) {
        adj[eu[i]].push_back(make_pair(ev[i], ew[i]));
        adj[ev[i]].push_back(make_pair(eu[i], ew[i]));
    }
    par.assign(n + 1, 0); pw.assign(n + 1, 0); dep.assign(n + 1, 0);
    ord.clear(); ord.reserve(n);
    vector<char> vis(n + 1, 0);
    queue<int> q; q.push(1); vis[1] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop(); ord.push_back(u);
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            if (!vis[v]) { vis[v] = 1; par[v] = u; pw[v] = adj[u][i].second; dep[v] = dep[u] + 1; q.push(v); }
        }
    }
    /* LCA */
    LOGT = 0; while ((1 << (LOGT + 1)) <= n) LOGT++;
    up.assign(LOGT + 1, vector<int>(n + 1, 1));
    for (int v = 1; v <= n; v++) up[0][v] = par[v] ? par[v] : v;
    for (int k = 1; k <= LOGT; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];

    downH.assign(n + 1, NEG); downM.assign(n + 1, -1); cv.assign(n + 1, NEG);
    b1v.assign(n + 1, NEG); b2v.assign(n + 1, NEG);
    b1n.assign(n + 1, 0); b2n.assign(n + 1, 0);
    b1c1.assign(n + 1, -1); b1c2.assign(n + 1, -1); b2c1.assign(n + 1, -1);

    /* bottom-up: children were already pushed into their parent */
    for (int i = n - 1; i >= 0; i--) {
        int x = ord[i];
        ll selfV = isBlack[x] ? 0 : NEG;
        downH[x] = max(selfV, b1v[x]);
        if (downH[x] <= NEG / 2) { downM[x] = -1; }
        else {
            int cnt = 0, onlyChild = -1, selfHit = 0;
            if (b1v[x] == downH[x]) { cnt += b1n[x]; if (b1n[x] == 1) onlyChild = b1c1[x]; }
            if (selfV == downH[x]) { cnt += 1; selfHit = 1; }
            if (cnt >= 2) downM[x] = x;
            else if (cnt == 1) downM[x] = selfHit ? x : downM[onlyChild];
            else downM[x] = x;
        }
        if (x != 1) {
            if (downH[x] <= NEG / 2) cv[x] = NEG;
            else {
                cv[x] = pw[x] + downH[x];
                int p = par[x];
                ll v = cv[x];
                if (v > b1v[p]) {
                    b2v[p] = b1v[p]; b2n[p] = b1n[p]; b2c1[p] = b1c1[p];
                    b1v[p] = v; b1n[p] = 1; b1c1[p] = x; b1c2[p] = -1;
                } else if (v == b1v[p]) {
                    b1n[p]++; if (b1c2[p] == -1) b1c2[p] = x;
                } else if (v > b2v[p]) {
                    b2v[p] = v; b2n[p] = 1; b2c1[p] = x;
                } else if (v == b2v[p]) {
                    b2n[p]++;
                }
            }
        }
    }
    /* top-down: process every non-root node as a child of its parent */
    upH.assign(n + 1, NEG); upM.assign(n + 1, -1);
    for (int i = 1; i < n; i++) {
        int c = ord[i], x = par[c];
        ll selfV = isBlack[x] ? 0 : NEG;
        ll vc = cv[c];
        ll cbest; int cn, crep;
        if (vc > NEG / 2 && vc == b1v[x]) {
            if (b1n[x] >= 2) { cbest = b1v[x]; cn = b1n[x] - 1; crep = (b1c1[x] != c ? b1c1[x] : b1c2[x]); }
            else { cbest = b2v[x]; cn = b2n[x]; crep = b2c1[x]; }
        } else { cbest = b1v[x]; cn = b1n[x]; crep = b1c1[x]; }
        ll Me = max(cbest, max(selfV, upH[x]));
        if (Me <= NEG / 2) { upH[c] = NEG; upM[c] = -1; continue; }
        int dcnt = 0, childHit = 0, selfHit = 0, upHit = 0;
        if (cbest == Me && cn > 0) { dcnt += cn; childHit = 1; }
        if (selfV == Me) { dcnt += 1; selfHit = 1; }
        if (upH[x] > NEG / 2 && upH[x] == Me) { dcnt += 1; upHit = 1; }
        upH[c] = pw[c] + Me;
        if (dcnt >= 2) upM[c] = x;
        else if (dcnt == 1) {
            if (childHit) upM[c] = downM[crep];
            else if (selfHit) upM[c] = x;
            else upM[c] = upM[x];
        } else upM[c] = x;
        (void)upHit;
    }
    /* per black node: direction count + path v..L coverage */
    diff.assign(n + 1, 0);
    for (int x = 1; x <= n; x++) {
        if (!isBlack[x]) continue;
        ll D = max(downH[x], upH[x]);
        if (D <= NEG / 2) continue;
        int dcnt = 0;
        if (b1v[x] == D) dcnt += b1n[x];
        if (upH[x] > NEG / 2 && upH[x] == D) dcnt += 1;
        if (dcnt != 1) continue;                 /* >=2 directions => never unhappy */
        int L = -1;
        if (b1v[x] == D && b1n[x] == 1) L = downM[b1c1[x]];
        else if (upH[x] > NEG / 2 && upH[x] == D) L = upM[x];
        if (L <= 0) continue;
        int l = lca(x, L);
        diff[x] += 1; diff[L] += 1; diff[l] -= 1;
        if (par[l] > 0) diff[par[l]] -= 1;
    }
    /* subtree sums by reverse accumulation */
    vector<ll> cover(n + 1);
    for (int v = 1; v <= n; v++) cover[v] = diff[v];
    for (int i = n - 1; i >= 1; i--) { int x = ord[i]; cover[par[x]] += cover[x]; }
    ans1 = 0; ans2 = 0;
    bool found = false;
    for (int x = 1; x <= n; x++) {
        if (isBlack[x]) continue;
        if (!found || cover[x] > ans1) { ans1 = cover[x]; ans2 = 1; found = true; }
        else if (cover[x] == ans1) ans2++;
    }
    if (!found) { ans1 = 0; ans2 = 0; }
}

#ifndef STRESS_MAIN
int main(void) {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    isBlack.assign(n + 1, 0);
    for (int i = 0; i < m; i++) { int x; scanf("%d", &x); isBlack[x] = 1; }
    vector<int> eu, ev; vector<ll> ew;
    for (int i = 0; i < n - 1; i++) {
        int u, v; ll l; scanf("%d %d %lld", &u, &v, &l);
        eu.push_back(u); ev.push_back(v); ew.push_back(l);
    }
    ll a1; int a2;
    solveCore(n, m, isBlack, eu, ev, ew, a1, a2);
    printf("%lld %d\n", a1, a2);
    return 0;
}
#endif

