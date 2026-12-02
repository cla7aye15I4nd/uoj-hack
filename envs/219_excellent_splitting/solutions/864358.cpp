#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#include <cmath>

using namespace std;

using i64 = long long;
using u64 = unsigned long long;
// using i128 = __int128;

int len;
string s;
vector<i64> a, b;

struct ST_tb {
    vector<vector<i64> > mina;
    vector<int> lg;

    void init(vector<int>& a) {
        int n = a.size();
        if (n == 0) return;
        lg.assign(n + 2, 0);
        lg[1] = 0;
        for (int i = 2; i <= n; i++) {
            lg[i] = lg[i / 2] + 1;
        }
        int k = lg[n] + 1;
        mina.assign(k, vector<i64>(n + 1, 0));
        for (int i = 0; i < n; i++) {
            mina[0][i] = a[i];
        }
        for (int j = 1; (1 << j) <= n; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                mina[j][i] = min(mina[j - 1][i], mina[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    i64 get(int l, int r) {
        if (l > r || l < 0 || r < 0) return 0;
        int k = lg[r - l + 1];
        return min(mina[k][l], mina[k][r - (1 << k) + 1]);
    }
};

struct SA {
    int n, k;
    string s;
    vector<int> sa, rk, temp, h;
    ST_tb st;

    bool cmp(int i, int j) {
        if (rk[i] != rk[j]) {
            return rk[i] < rk[j];
        } else {
            int ik = i + k, jk = j + k;
            int resi = ik >= n ? -1 : rk[ik];
            int resj = jk >= n ? -1 : rk[jk];
            return resi < resj;
        }
    }

    void calc() {
        for (int i = 0; i < n; i++) {
            sa[i] = i;
            rk[i] = s[i];
        }
        for (k = 1; k < n; k <<= 1) {
            sort(sa.begin(), sa.end(), [&](int i, int j) { return cmp(i, j); });
            temp[sa[0]] = 0;
            for (int i = 0; i < n - 1; i++) {
                temp[sa[i + 1]] = temp[sa[i]] + (cmp(sa[i], sa[i + 1]) ? 1 : 0);
            }
            for (int i = 0; i < n; i++) {
                rk[i] = temp[i];
            }
            if (rk[sa[n - 1]] == n - 1) break;
        }
    }

    void get_height() {
        k = 0;
        for (int i = 0; i < n; i++) {
            if (rk[i] == 0) {
                k = 0;
                continue;
            }
            if (k) k--;
            int j = sa[rk[i] - 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) {
                k++;
            }
            h[rk[i]] = k;
        }
    }

    void init(string ss) {
        s = ss;
        n = s.length();
        k = 0;
        sa.assign(n, 0);
        rk.assign(n, 0);
        temp.assign(n, 0);
        h.assign(n, 0);
        calc();
        get_height();
        st.init(h);
    }

    int lcp(int i, int j) {
        if (i == j) return n - i;
        int l = rk[i], r = rk[j];
        if (l > r) swap(l, r);
        return st.get(l + 1, r);
    }
} A, B;

void solve() {
    cin >> s;
    len = s.length();
    A.init(s);
    reverse(s.begin(), s.end());
    B.init(s);
    reverse(s.begin(), s.end());
    a.assign(len + 6, 0);
    b.assign(len + 6, 0);
    for (int l = 1; l * 2 <= len; l++) {
        for (int i = 0; i + l < len; i += l) {
            int j = i + l;
            int lcp = A.lcp(i, j);
            if (lcp > l) lcp = l;
            int lcs = B.lcp(len - i - 1, len - j - 1);
            if (lcs > l) lcs = l;
            if (lcp + lcs >= l) {
                int left = max(0, i - lcs + 1);
                int right = min(len - 2 * l, i + lcp - l);
                if (left <= right) {
                    a[left]++;
                    a[right + 1]--;
                    b[left + 2 * l - 1]++;
                    b[right + 2 * l]--;
                }
            }
        }
    }
    for (int i = 1; i < len; i++) {
        a[i] += a[i - 1];
        b[i] += b[i - 1];
    }
    i64 ans = 0;
    for (int i = 0; i < len - 1; i++) {
        ans = ans + b[i] * a[i + 1];
    }
    cout << ans << '\n';
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
