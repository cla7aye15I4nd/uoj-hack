#include <bits/stdc++.h>

using namespace std;

int T, n;
int vis[20], best, zong;
int dan() {
    int tot = 0;
    for (int i = 1; i <= 13; i++)
        if (vis[i]) tot++;
    if (vis[14] || vis[15]) tot++;
    return tot;
}
void dfs(int step);
void dai(int lim, int zu, int zhang, int step) {
    for (int i = 1; i <= 13; i++) {
        if (vis[i] >= lim) {
            vis[i] -= lim;
            for (int j = 1; j <= 15; j++) {
                if (vis[j] >= zhang && i != j) {
                    vis[j] -= zhang;
                    if (zu == 1) dfs(step + 1);
                    else
                        for (int k = j; k <= 15; k++)
                            if (vis[k] >= zhang && i != k) {
                                vis[k] -= zhang;
                                dfs(step + 1);
                                vis[k] += zhang;
                            }
                    vis[j] += zhang;
                }
            }
            vis[i] += lim;
        }
    }
}
void shun(int lim, int zhang, int step) {
    for (int i = 1; i + lim - 1 <= 12; i++) {
        if (vis[i] >= zhang) {
            int j = i;
            while (j <= 12 && vis[j] >= zhang) {
                vis[j] -= zhang;
                j++;
            }
            for (int k = j - 1; k >= i; k--) {
                if (k - i + 1 >= lim) dfs(step + 1);
                vis[k] += zhang;
            }
        }
    }
}

void dfs(int step) {
    zong++;
    if (zong >= 500000) return;
    best = min(best, dan() + step);
    if (step + 1 >= best) return;
    dai(4, 2, 1, step);
    dai(4, 2, 2, step);
    shun(5, 1, step);
    shun(3, 2, step);
    shun(2, 3, step);
    dai(3, 1, 1, step);
    dai(3, 1, 2, step);
}

void work() {
    int a, b;
    memset(vis, 0, sizeof vis);
    for (int i = 1; i <= n; i++) {
        cin >> a>> b;
        if (a == 1) vis[12]++;
        else if (a == 2) vis[13]++;
        else if (a == 0) vis[13 + b]++;
        else vis[a - 2]++;
    }
    best = n;
    zong = 0;
    dfs(0);
    cout << best<< "\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> T>> n;
    while (T--) work();
    return 0;
}
