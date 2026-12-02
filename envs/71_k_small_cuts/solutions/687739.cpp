#include <iostream>
#include <algorithm>
#include <queue>
#include <cstring>

typedef long long ll;
typedef double lf;

// #define DEBUG 1
struct IO
{
    #define MAXSIZE (1 << 20)
    #define isdigit(x) (x >= '0' && x <= '9')
    char buf[MAXSIZE], *p1, *p2;
    char pbuf[MAXSIZE], *pp;
    #if DEBUG
    #else
    IO() : p1(buf), p2(buf), pp(pbuf) {}
    ~IO() {fwrite(pbuf, 1, pp - pbuf, stdout);}
    #endif
    #define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, MAXSIZE, stdin), p1 == p2) ? ' ' : *p1++)
    #define blank(x) (x == ' ' || x == '\n' || x == '\r' || x == '\t')

    template <typename T>
    void Read(T &x)
    {
        #if DEBUG
        std::cin >> x;
        #else
        bool sign = 0; char ch = gc(); x = 0;
        for (; !isdigit(ch); ch = gc())
            if (ch == '-') sign = 1;
        for (; isdigit(ch); ch = gc()) x = x * 10 + (ch ^ 48);
        if (sign) x = -x;
        #endif
    }
    void Read(char *s)
    {
        #if DEBUG
        std::cin >> s;
        #else
        char ch = gc();
        for (; blank(ch); ch = gc());
        for (; !blank(ch); ch = gc()) *s++ = ch;
        *s = 0;
        #endif
    }
    void Read(char &c) {for (c = gc(); blank(c); c = gc());}

    void Push(const char &c)
    {
        #if DEBUG
        putchar(c);
        #else
        if (pp - pbuf == MAXSIZE) fwrite(pbuf, 1, MAXSIZE, stdout), pp = pbuf;
        *pp++ = c;
        #endif
    }
    template <typename T>
    void Write(T x)
    {
        if (x < 0) x = -x, Push('-');
        static T sta[35];
        int top = 0;
        do sta[top++] = x % 10, x /= 10; while (x);
        while (top) Push(sta[--top] ^ 48);
    }
    template <typename T>
    void Write(T x, char lst) {Write(x), Push(lst);}
} IO;
#define Read(x) IO.Read(x)
#define Write(x, y) IO.Write(x, y)
#define Put(x) IO.Push(x)

using namespace std;

const int MAXM = 3e5 + 10;

int n, m, S, T, K;
struct EEdge
{
    int u, v, w;
}Ed[MAXM];

namespace Solution1
{
    const int MAXN = 15, MAXM = 25, MAXK = 2e6 + 10;

    struct Edge
    {
        int u, v, w;
    }e[MAXM];
    vector <pair <int, int> > to[MAXN];
    bool avl[MAXM], vis[MAXN];
    void DFS(int u)
    {
        vis[u] = 1;
        for (auto [v, id] : to[u])
            if (!avl[id] && !vis[v]) DFS(v);
    }

    int res[MAXK], tot;

    inline void Solve()
    {
        for (int i = 1; i <= m; i++)
        {
            e[i].u = Ed[i].u, e[i].v = Ed[i].v, e[i].w = Ed[i].w;
            to[e[i].u].emplace_back(e[i].v, i);
        }
        for (int s = 0; s < (1 << m); s++)
        {
            int cur = 0;
            for (int i = 1; i <= m; i++)
                if (s & (1 << i - 1)) avl[i] = 1, cur += e[i].w;
                else avl[i] = 0;
            for (int i = 1; i <= n; i++) vis[i] = 0;
            DFS(S);
            if (!vis[T]) res[++tot] = cur;
        }
        sort(res + 1, res + tot + 1);
        for (int i = 1; i <= K; i++)
        {
            if (i > tot) {cout << "-1\n"; break;}
            cout << res[i] << '\n';
        }
    }
}

namespace Solution2
{
    const int MAXN = 15e4 + 10, MAXM = 3e5 + 10, MAXK = 5e5 + 10;
    
    ll ed[MAXN][2];
    struct Data
    {
        ll x, y;
        bool operator < (const Data u) const {return (x == u.x ? y < u.y : x < u.x);}
    }a[MAXN];
    int tot;

    struct Node
    {
        ll ans; int x, k;
        bool operator < (const Node u) const {return ans > u.ans;}
    };
    priority_queue <Node> q;

    inline void Solve()
    {
        for (int i = 1, u, v, w; i <= m; i++)
        {
            u = Ed[i].u, v = Ed[i].v, w = Ed[i].w;
            if (u == S) ed[v][ed[v][0] != 0] = w;
            else ed[u][ed[u][0] != 0] = w;
        }
        ll sum = 0;
        for (int i = 1; i <= n; i++)
        {
            if (i == S || i == T) continue;
            if (ed[i][0] > ed[i][1]) swap(ed[i][0], ed[i][1]);
            sum += ed[i][0];
            a[++tot] = Data{ed[i][1] - ed[i][0], ed[i][0]};
        }
        sort(a + 1, a + tot + 1);
        cout << sum << '\n', K--;
        if (!K) return;
        if (!tot) return cout << "-1\n", void();
        q.push(Node{sum + a[1].x, 1, 1});
        while (!q.empty() && K)
        {
            auto u = q.top(); q.pop(); K--;
            cout << u.ans << '\n';
            if (u.k != 2) q.push(Node{u.ans + a[u.x].y, u.x, 2});
            if (u.x < tot)
            {
                if (u.k == 1) q.push(Node{u.ans - a[u.x].x + a[u.x + 1].x, u.x + 1, 1});
                q.push(Node{u.ans + a[u.x + 1].x, u.x + 1, 1});
            }
        }
        if (K) cout << "-1\n";
    }
}

namespace Solution3
{
    const int MAXN = 55, MAXM = 1510, MAXK = 110;

    struct Edge
    {
        int u, v, w;
    }e[MAXM];

    struct FlowEdge
    {
        int v, nxt, c, f;
    };
    struct Flow
    {
        FlowEdge e[MAXM << 1];
        int head[MAXN], tot;
        inline void AddEdge(int u, int v, int w)
        {
            e[++tot] = FlowEdge{v, head[u], w, 0}, head[u] = tot;
            e[++tot] = FlowEdge{u, head[v], 0, 0}, head[v] = tot;
        }
        Flow() {memset(head, -1, sizeof(head)), tot = -1;}
        int fs, ft;
        int cur[MAXN], lvl[MAXN];
        queue <int> q;
        inline bool BFS()
        {
            while (!q.empty()) q.pop();
            for (int i = 1; i <= n; i++) lvl[i] = -1;
            lvl[fs] = 0, q.push(fs);
            while (!q.empty())
            {
                int u = q.front(); q.pop();
                for (int i = head[u]; ~i; i = e[i].nxt)
                {
                    int v = e[i].v;
                    if (lvl[v] == -1 && e[i].c > e[i].f)
                    {
                        lvl[v] = lvl[u] + 1, q.push(v);
                        if (v == ft) return 1;
                    }
                }
            }
            return 0;
        }
        int DFS(int u, int cap)
        {
            if (u == ft || !cap) return cap;
            int flow = 0, sum;
            for (int &i = cur[u]; ~i; i = e[i].nxt)
            {
                int v = e[i].v;
                if (lvl[v] == lvl[u] + 1 && e[i].c > e[i].f)
                {
                    sum = DFS(v, min(cap, e[i].c - e[i].f));
                    if (!sum) {lvl[v] = -1; continue;}
                    e[i].f += sum, e[i ^ 1].f -= sum;
                    flow += sum, cap -= sum;
                    if (!cap) break;
                }
            }
            return flow;
        }
        inline int Dinic(int FS, int FT)
        {
            if (FS == FT) return 2e9;
            fs = FS, ft = FT;
            // for (int i = 0; i <= tot; i++) cout << e[i].v << ' ' << e[i].c << ' ' << e[i].f << '\n';
            ll flow = 0;
            while (BFS())
            {
                for (int i = 1; i <= n; i++) cur[i] = head[i];
                flow += DFS(fs, 2e9);
                if (flow >= 1e8) return 2e9;
            }
            if (flow > 2e9) flow = 2e9;
            // cout << "Flow " << flow << '\n';
            return flow;
        }
        bool cut[MAXM], vis[MAXN];
        void DFS2(int u)
        {
            vis[u] = 1;
            for (int i = head[u]; ~i; i = e[i].nxt)
            {
                int v = e[i].v;
                if (!vis[v] && e[i].c > e[i].f) DFS2(v);
            }
        }
        inline void GetCut()
        {
            for (int i = 1; i <= n; i++) vis[i] = 0;
            DFS2(fs);
            for (int i = 1; i <= m; i++)
                if (vis[Solution3::e[i].u] && !vis[Solution3::e[i].v]) cut[i] = 1;
                else cut[i] = 0;
        }
    }G, G1, G2;

    int afx[MAXN], afy[MAXN];
    bool visx[MAXN], visy[MAXN];
    struct State
    {
        int fix[MAXM]; // 1:Choose 2:Ban
        int ans, pre;
        bool operator < (const State &u) const {return ans > u.ans;}
        inline void FindSuc()
        {
            G1 = G, ans = pre = 0;
            for (int i = 1, j = 0; i <= m; i++, j += 2)
                if (fix[i] == 1) ans += e[i].w, G1.e[j].c = 0;
                else if (fix[i] == 2) G1.e[j].c = 2e9;
            ans += G1.Dinic(S, T), G1.GetCut();
            for (int i = 1; i <= n; i++) afx[i] = afy[i] = 2e9, visx[i] = visy[i] = 0;
            int res = 2e9, cur;
            for (int i = 1; i <= m; i++)
            {
                if (fix[i]) continue;
                if (G1.cut[i])
                {
                    if (!visx[e[i].u]) G2 = G1, afx[e[i].u] = G2.Dinic(S, e[i].u), visx[e[i].u] = 1;
                    if (!visy[e[i].v]) G2 = G1, afy[e[i].v] = G2.Dinic(e[i].v, T), visy[e[i].v] = 1;
                    cur = min(afx[e[i].u], afy[e[i].v]);
                    if (cur < res) res = cur, pre = i;
                }
                else if (e[i].w < res) res = e[i].w, pre = i;
            }
            if (res == 2e9) ans = 2e9;
            else ans += res;
            // cout << "Suc " << ans << ' ' << pre << '\n';
        }
    }st1, st2;
    priority_queue <State> q;

    inline void Solve()
    {
        for (int i = 1; i <= m; i++)
        {
            e[i].u = Ed[i].u, e[i].v = Ed[i].v, e[i].w = Ed[i].w;
            G.AddEdge(e[i].u, e[i].v, e[i].w);
        }
        G1 = G;
        int ans = G1.Dinic(S, T);
        cout << ans << '\n', K--;
        if (!K) return;
        st1.FindSuc();
        if (st1.ans == 2e9) return cout << "-1\n", void();
        q.push(st1);
        while (!q.empty() && K)
        {
            st1 = q.top(); q.pop(), K--;
            cout << st1.ans << '\n';
            st2 = st1, st2.fix[st1.pre] = 1, st2.FindSuc();
            if (st2.ans < 2e9) q.push(st2);
            st2.fix[st1.pre] = 2, st2.FindSuc();
            if (st2.ans < 2e9) q.push(st2); 
        }
        if (K) cout << "-1\n";
    }
}

int main()
{
    // freopen("A.in", "r", stdin);
    // freopen("A.out", "w", stdout);
    #if DEBUG
    #else
    ios::sync_with_stdio(0), cin.tie(0);
    #endif
    Read(n), Read(m), Read(S), Read(T), Read(K);
    int mx = 0;
    for (int i = 1; i <= m; i++) Read(Ed[i].u), Read(Ed[i].v), Read(Ed[i].w), mx = max(mx, Ed[i].w);
    if (n <= 10 && m <= 20 && mx <= 65536) Solution1::Solve();
    else if (n <= 50 && m <= 1500 && K <= 100 && mx <= 65536) Solution3::Solve();
    else Solution2::Solve();
    return 0;
}
