#include <bits/stdc++.h>
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) static_cast<int>((x).size())
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define forn(i, n) rep(i, 0, n)
#define rep1(i, a, b) for (int i = (a); i <= (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define fore(e, c) for (auto e:(c))
#define loop while(true)

using namespace std;
using i32 = int32_t;
using i64 = int64_t;
using i128 = __int128_t;
using u128 = __uint128_t;
using u32 = uint32_t;
using u64 = uint64_t;
using f32 = float;
using f64 = double;
using f128 = long double;

constexpr bool multi_test = false;
constexpr i32 maxn = 1e6+5;
i32 head[maxn] {},tot=0;
struct {
    i32 to,nxt;
} es[2*maxn];


i64 shift(i64 x) {
    x+=10961145;
    x^=x<<13;
    x^=x>>7;
    x^=x<<17;
    return x;
}

set<i64> st;

i64 h(i32 f, i32 u) {
    i64 res=1;
    for (i32 i=head[u];i>0;i=es[i].nxt) {
        i32 v=es[i].to;
        if (v==f) continue;
        res+=h(u,v);
    }
    st.insert(res);
    return shift(res);
}

void solve() {
    i32 n;
    cin>>n;
    forn(i,n-1) {
        i32 a,b;
        cin>>a>>b;
        es[++tot]={a,head[b]};
        head[b]=tot;
        es[++tot]={b,head[a]};
        head[a]=tot;
    }
    h(0,1);
    cout<<st.size();
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    if (multi_test) cin >> t;
    while (t--) solve();
}

