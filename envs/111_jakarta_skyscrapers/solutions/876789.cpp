#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ULL;
const int N = 30010, P = (1 << 30);
int n, m, b[N], p[N];
vector <int> g[N];
struct Doge { int abi, pos, tim; Doge(int abi, int pos, int tim) : abi(abi), pos(pos), tim(tim) { } } ;
bitset <P> st;

inline ULL turn(int abi, int pos) { return ((ULL)(pos) << 15) | abi; }

int bfs() {
    queue <Doge> que;
    for (int id : g[b[0]]) {
        if (id == 1) return 0;
        st.set(turn(p[id], b[0]));
        que.push(Doge(p[id], b[0], 0));
    }
    while (que.size()) {
        Doge a = que.front();
        que.pop();
        if (a.pos + a.abi < n && !st.test(turn(a.abi, a.pos + a.abi))) {
            st.set(turn(a.abi, a.pos + a.abi));
            que.push(Doge(a.abi, a.pos + a.abi, a.tim + 1));
            for (int id : g[a.pos + a.abi]) {
                if (id == 1) return a.tim + 1;
                if (p[id] == a.abi) continue;
                if (!st.test(turn(p[id], a.pos + a.abi))) {
                    st.set(turn(p[id], a.pos + a.abi));
                    que.push(Doge(p[id], a.pos + a.abi, a.tim + 1));
                }
            }
        }
        if (a.pos - a.abi >= 0 && !st.test(turn(a.abi, a.pos - a.abi))) {
            st.set(turn(a.abi, a.pos - a.abi));
            que.push(Doge(a.abi, a.pos - a.abi, a.tim + 1));
            for (int id : g[a.pos - a.abi]) {
                if (id == 1) return a.tim + 1;
                if (p[id] == a.abi) continue;
                if (!st.test(turn(p[id], a.pos - a.abi))) {
                    st.set(turn(p[id], a.pos - a.abi));
                    que.push(Doge(p[id], a.pos - a.abi, a.tim + 1));
                }
            }
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        cin >> b[i] >> p[i];
        g[b[i]].push_back(i);
    }
    printf("%d\n", bfs());
    return 0;
}
