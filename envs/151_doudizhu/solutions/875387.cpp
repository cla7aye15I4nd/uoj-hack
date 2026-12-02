#include <bits/stdc++.h>
using namespace std;

int T, n, ans;
int cnt[18]; // 3..15 表示 3..A,2 ; 16 小王, 17 大王
int memo[24][12][8][6][3]; // c1, c2, c3, c4, w

int solve(int c1, int c2, int c3, int c4, int w) {
    if (c1 == 0 && c2 == 0 && c3 == 0 && c4 == 0 && w == 0) return 0;
    if (memo[c1][c2][c3][c4][w] != -1) return memo[c1][c2][c3][c4][w];
    int res = 100;

    // 拆牌（不消耗步数）
    if (c2 > 0) res = min(res, solve(c1 + 2, c2 - 1, c3, c4, w));
    if (c3 > 0) {
        res = min(res, solve(c1 + 1, c2 + 1, c3 - 1, c4, w));
        res = min(res, solve(c1 + 3, c2, c3 - 1, c4, w));
    }
    if (c4 > 0) {
        res = min(res, solve(c1, c2 + 2, c3, c4 - 1, w));
        res = min(res, solve(c1 + 1, c2, c3 + 1, c4 - 1, w));
        res = min(res, solve(c1 + 4, c2, c3, c4 - 1, w));
    }

    // 出牌
    if (w == 2) res = min(res, 1 + solve(c1, c2, c3, c4, 0)); // 火箭
    if (w == 1) res = min(res, 1 + solve(c1, c2, c3, c4, 0)); // 单王
    if (c1 > 0) res = min(res, 1 + solve(c1 - 1, c2, c3, c4, w)); // 单张
    if (c2 > 0) res = min(res, 1 + solve(c1, c2 - 1, c3, c4, w)); // 对子
    if (c3 > 0) res = min(res, 1 + solve(c1, c2, c3 - 1, c4, w)); // 三张
    if (c4 > 0) res = min(res, 1 + solve(c1, c2, c3, c4 - 1, w)); // 炸弹

    // 三带一
    if (c3 > 0 && c1 > 0) res = min(res, 1 + solve(c1 - 1, c2, c3 - 1, c4, w));
    if (c3 > 0 && w > 0) res = min(res, 1 + solve(c1, c2, c3 - 1, c4, w - 1));
    // 三带二
    if (c3 > 0 && c2 > 0) res = min(res, 1 + solve(c1, c2 - 1, c3 - 1, c4, w));

    // 四带二（带两张单牌）
    if (c4 > 0 && c1 >= 2) res = min(res, 1 + solve(c1 - 2, c2, c3, c4 - 1, w));
    if (c4 > 0 && c1 >= 1 && w >= 1) res = min(res, 1 + solve(c1 - 1, c2, c3, c4 - 1, w - 1));
    if (c4 > 0 && w >= 2) res = min(res, 1 + solve(c1, c2, c3, c4 - 1, w - 2));
    // 四带二（带两对）
    if (c4 > 0 && c2 >= 2) res = min(res, 1 + solve(c1, c2 - 2, c3, c4 - 1, w));

    return memo[c1][c2][c3][c4][w] = res;
}

void dfs(int step, int start) {
    if (step >= ans) return;

    // 统计剩余非顺子牌型
    int c1 = 0, c2 = 0, c3 = 0, c4 = 0, w = 0;
    for (int i = 3; i <= 15; i++) {
        if (cnt[i] == 1) c1++;
        else if (cnt[i] == 2) c2++;
        else if (cnt[i] == 3) c3++;
        else if (cnt[i] == 4) c4++;
    }
    w = cnt[16] + cnt[17];

    int rest = solve(c1, c2, c3, c4, w);
    if (step + rest < ans) ans = step + rest;
    if (step >= ans) return;

    // 枚举单顺子（长度 >= 5）
    for (int i = start; i <= 14; i++) {
        if (cnt[i] == 0) continue;
        int j = i;
        while (j <= 14 && cnt[j] > 0) j++;
        for (int len = 5; len <= j - i; len++) {
            for (int k = i; k < i + len; k++) cnt[k]--;
            dfs(step + 1, i);
            for (int k = i; k < i + len; k++) cnt[k]++;
        }
    }

    // 枚举双顺子（长度 >= 3 对）
    for (int i = start; i <= 14; i++) {
        if (cnt[i] < 2) continue;
        int j = i;
        while (j <= 14 && cnt[j] >= 2) j++;
        for (int len = 3; len <= j - i; len++) {
            for (int k = i; k < i + len; k++) cnt[k] -= 2;
            dfs(step + 1, i);
            for (int k = i; k < i + len; k++) cnt[k] += 2;
        }
    }

    // 枚举三顺子（长度 >= 2 组）
    for (int i = start; i <= 14; i++) {
        if (cnt[i] < 3) continue;
        int j = i;
        while (j <= 14 && cnt[j] >= 3) j++;
        for (int len = 2; len <= j - i; len++) {
            for (int k = i; k < i + len; k++) cnt[k] -= 3;
            dfs(step + 1, i);
            for (int k = i; k < i + len; k++) cnt[k] += 3;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    memset(memo, -1, sizeof(memo));

    cin >> T >> n;
    while (T--) {
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; i++) {
            int a, b;
            cin >> a >> b;
            int p;
            if (a == 0) p = (b == 1) ? 16 : 17;
            else if (a == 1) p = 14;
            else if (a == 2) p = 15;
            else p = a;
            cnt[p]++;
        }
        ans = n;
        dfs(0, 3);
        cout << ans << "\n";
    }
    return 0;
}
