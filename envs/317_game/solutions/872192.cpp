// Problem: #317. 【NOI2017】游戏
// Contest: UOJ
// URL: https://uoj.ac/problem/317
// Memory Limit: 512 MB
// Time Limit: 2000 ms
// Author: lkjlkjlkj2012
// Time: 2026-08-31 13:00:41
//
// Powered by CP Editor (https://cpeditor.org)

#include <bits/stdc++.h>
using namespace std;

// #define int long long
int          n, d, m, qi[100005], qj[100005];
char         qhi[100005], qhj[100005];
string       ss;
int          id[50005][2], cnt;
vector<char> ava[50005];
bool         inst[100005];
int          dfn[100005], low[100005], cntd;
int          scc[100005], scccnt;
stack<int>   s;
vector<int>  e[100005];

void tarjan(int u)
{
    dfn[u] = low[u] = ++cntd;
    s.push(u);
    inst[u] = true;
    for(int v: e[u])
        if(!dfn[v])
        {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }
        else if(inst[v])
            low[u] = min(low[u], dfn[v]);
    if(low[u] == dfn[u])
    {
        scccnt++;
        while(s.top() != u)
        {
            scc[s.top()]  = scccnt;
            inst[s.top()] = false;
            s.pop();
        }
        scc[u]  = scccnt;
        inst[u] = false;
        s.pop();
    }
}

void ade(int u, int v)
{
    e[u].push_back(v);
}

signed main()
{
    ios::sync_with_stdio(0), cin.tie(0);
    cin >> n >> d >> ss >> m;
    for(int i = 1; i <= n; i++)
        id[i][0] = ++cnt, id[i][1] = ++cnt;
    for(int i = 1; i <= m; i++)
        cin >> qi[i] >> qhi[i] >> qj[i] >> qhj[i];
    mt19937 mt(
        chrono::high_resolution_clock::now().time_since_epoch().count()
        % 998244353
    );
    uniform_int_distribution<> rd(0, 2);
    for(int ti = 1; ti <= 100; ti++)
    {
        cntd = scccnt = 0;
        for(int i = 1; i <= cnt; i++)
            e[i].clear(), inst[i] = dfn[i] = low[i] = scc[i] = 0;
        while(!s.empty())
            s.pop();
        for(int i = 1; i <= n; i++)
        {
            ava[i].clear();
            int ban = (ss[i - 1] == 'x' ? rd(mt) : ss[i - 1] - 'a');
            for(int k = 0; k <= 2; k++)
                if(k != ban)
                    ava[i].push_back('A' + k);
        }
        for(int i = 1; i <= m; i++)
        {
            int  u = qi[i], v = qj[i];
            char qu = qhi[i], qv = qhj[i];
            int  ui = find(ava[u].begin(), ava[u].end(), qu) - ava[u].begin(),
                vi  = find(ava[v].begin(), ava[v].end(), qv) - ava[v].begin();
            if(ui == 2)
                continue;
            if(vi == 2)
            {
                // u can not be ui
                ade(id[u][ui], id[u][ui ^ 1]);
                continue;
            }
            ade(id[u][ui], id[v][vi]);
            ade(id[v][vi ^ 1], id[u][ui ^ 1]);
        }
        for(int i = 1; i <= cnt; i++)
            if(!dfn[i])
                tarjan(i);
        for(int i = 1; i <= n; i++)
            if(scc[id[i][0]] == scc[id[i][1]])
                goto next;
        for(int i = 1; i <= n; i++)
            cout << ava[i][scc[id[i][0]] < scc[id[i][1]] ? 0 : 1];
        goto end;
    next:;
    }
    cout << "-1";
end:
    return 0;
}

