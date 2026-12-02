#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 3e4 + 5;

int n; char s[N];
ll f[N],g[N];

struct SA
{
    int sa[N],rk[N << 1],h[N],st[N][35],LOG2[N];
    int cnt[N],id[N],resrk[N << 1];
    void build(char *s,int n)
    {
        int ccnt = 26; memset(cnt,0,sizeof(int) * (ccnt + 1));
        memset(rk,0,sizeof(int) * (2 * n + 1));
        for(int i = 1; i <= n; i++) cnt[rk[i] = s[i] - 'a' + 1]++;
        for(int i = 1; i <= ccnt; i++) cnt[i] += cnt[i - 1];
        for(int i = n; i >= 1; i--) sa[cnt[rk[i]]--] = i;
        auto cmp = [&](int x,int y,int w) {
            return (bool)(resrk[x] == resrk[y] && resrk[x + w] == resrk[y + w]);
        };
        for(int w = 1; w < n; w <<= 1)
        {
            int p = 0;
            for(int i = n; i > n - w; i--) id[++p] = i;
            for(int i = 1; i <= n; i++) if(sa[i] > w) id[++p] = sa[i] - w;
            memset(cnt,0,sizeof(int) * (ccnt + 1));
            for(int i = 1; i <= n; i++) cnt[rk[id[i]]]++;
            for(int i = 1; i <= ccnt; i++) cnt[i] += cnt[i - 1];
            for(int i = n; i >= 1; i--) sa[cnt[rk[id[i]]]--] = id[i];
            memcpy(resrk,rk,sizeof(int) * (2 * n + 1));
            int tot = 0; rk[sa[1]] = ++tot;
            for(int i = 2; i <= n; i++)
                rk[sa[i]] = cmp(sa[i],sa[i - 1],w)? tot : ++tot;
            if(tot == n) break; ccnt = tot;
        }
        int th = 0;
        for(int i = 1; i <= n; i++)
        {
            if(th) th--;
            int j = sa[rk[i] - 1];
            while(s[j + th] == s[i + th]) th++;
            h[rk[i]] = th;
        }
        for(int i = 1; i <= n; i++) st[i][0] = h[i];
        for(int k = 1; (1 << k) <= n; k++)
            for(int i = 1; i + (1 << k) - 1 <= n; i++)
                st[i][k] = min(st[i][k - 1],st[i + (1 << (k - 1))][k - 1]);
        for(int i = 2; i <= n; i++) LOG2[i] = LOG2[i / 2] + 1;
    }
    inline int lcp(int x,int y)
    {
        if(x == y) return n - x + 1;
        int xx = rk[x],yy = rk[y];
        if(xx > yy) swap(xx,yy); xx++;
        int k = LOG2[yy - xx + 1];
        return min(st[xx][k],st[yy - (1 << k) + 1][k]);
    }
} SA1,SA2;

void solve()
{
    cin >> (s + 1); n = strlen(s + 1);
    SA1.build(s,n); reverse(s + 1,s + n + 1);
    SA2.build(s,n); reverse(s + 1,s + n + 1);
    memset(f,0,sizeof(ll) * (n + 1));
    memset(g,0,sizeof(ll) * (n + 1));
    for(int len = 1; len <= n / 2; len++)
        for(int i = len,j = i + len; j <= n; i += len,j += len)
        {
            int lcp = min(SA1.lcp(i,j),len);
            int lcs = min(SA2.lcp(n - j + 2,n - i + 2),len - 1); // to avoid double counting([i,j])
            if(lcp + lcs >= len)
            {
                int mv = lcp + lcs - len + 1;
                f[j + lcp - mv]++; f[j + lcp]--;
                g[i - lcs]++; g[i - lcs + mv]--;  // to avoid double counting([i,j])
            }
        }
    for(int i = 1; i <= n; i++) f[i] += f[i - 1],g[i] += g[i - 1];
    // for(int i = 1; i <= n; i++) cout << f[i] << " "; cout << "\n";
    // for(int i = 1; i <= n; i++) cout << g[i] << " "; cout << "\n";
    ll ans = 0;
    for(int i = 1; i < n; i++) ans += f[i] * g[i + 1];
    cout << ans << "\n";
}

int main()
{
    // freopen("test.in","r",stdin);
    // freopen("test.txt","w",stdout);
    int T; cin >> T;
    while(T--) solve();
    return 0;
}
