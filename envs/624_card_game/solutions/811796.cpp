#include <bits/stdc++.h>

constexpr int INF = 1e9;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;

    std::vector<int> a(n), b(n);

    for (auto &i : a) {
        std::cin >> i;
    }

    for (auto &i : b) {
        std::cin >> i;
    }

    std::vector<int> c(n), cc(n, -INF);

    for (int i = n - 1; i >= 0; i--) {
        c[i] = std::min(a[i], b[i]);

        if (i + 1 < n) {
            cc[i] = cc[i + 1];

            if (c[i + 1] > c[i]) {
                cc[i] = std::max(cc[i], c[i]);
                c[i] = c[i + 1];
            } else {
                cc[i] = std::max(cc[i], c[i + 1]);
            }
        }
    }

    std::vector<int> d(n), order(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int x, int y) {
        return b[x] < b[y];
    });

    std::vector<int> e(n);
    std::vector<std::vector<int>> buc(n);

    for (int i = 0, j = 0, val = -INF; i < n; i++) {
        while (j < n && b[order[j]] < a[i]) {
            e[j] = val;
            buc[i].emplace_back(j);
            val = std::max(val, a[order[j]]);
            j++;
        }

        d[i] = val;
    }

    int answer = a.back() - a.front();

    for (int i = 0, pre_max = -INF, pre_min = INF; i <= m; i++) {
        for (auto k : buc[i]) {
            if (pre_min < b[order[k]]) {
                continue;
            }

            int j = n - (m - i - (order[k] >= i));

            if (j > n) {
                continue;
            }

            if (order[k] >= j) {
                j--;
            }

            int max = std::max(pre_max, e[k]);

            if (j < n) {
                if (order[k] < j || c[j] != std::min(a[order[k]], b[order[k]])) {
                    max = std::max(max, c[j]);
                } else {
                    max = std::max(max, cc[j]);
                }
            }

            if (j - 1 != order[k]) {
                max = std::max(max, a[j - 1]);
            } else if (j - 1 != i) {
                max = std::max(max, a[j - 2]);
            }

            answer = std::min(answer, max - b[order[k]]);
        }

        if (pre_min < a[i]) {
            break;
        }

        int j = n - (m - i);
        int max = std::max(pre_max, d[i]);

        if (j < n) {
            max = std::max(max, c[j]);
        }

        max = std::max(max, a[j - 1]);

        answer = std::min(answer, max - a[i]);

        pre_max = std::max(pre_max, b[i]);
        pre_min = std::min(pre_min, b[i]);
    }

    std::cout << answer << '\n';

    return 0;
}
