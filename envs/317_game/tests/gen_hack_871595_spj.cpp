// Generator for UOJ #317 hack against submission #871595:
// Forces unique valid assignment BCBABCCA at the 8 'x' positions; under
// 871595's fixed seed mt19937(0xd000721) shuffle of 3^8=6561 assignments,
// the earliest compatible assignment is at index 218, causing its 1.9s
// wall-clock cutoff (on 3*N = 150000 variables) to abort early and output -1.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = 50000, d = 8, m = 100000;
    cout << n << " " << d << "\n";
    string s(n, 'c');
    int xpos[8] = {100, 7000, 14000, 21000, 28000, 35000, 42000, 49000};
    const char *target = "BCBABCCA";
    for (int k = 0; k < 8; k++) s[xpos[k] - 1] = 'x';
    cout << s << "\n" << m << "\n";

    int cnt = 0;
    for (int k = 0; k < 8; k++) {
        char t = target[k];
        for (char c : {'A', 'B', 'C'}) {
            if (c != t) {
                cout << xpos[k] << " " << c << " " << xpos[k] << " " << t << "\n";
                cnt++;
            }
        }
    }

    vector<int> rem;
    for (int i = 1; i <= n; i++) {
        bool is_x = false;
        for (int k = 0; k < 8; k++) if (xpos[k] == i) is_x = true;
        if (!is_x) rem.push_back(i);
    }
    mt19937 rng(12345);
    shuffle(rem.begin(), rem.end(), rng);
    int B = 2000;
    vector<tuple<int, char, int, char>> edges;
    for (int base = 0; base < (int)rem.size(); base += B) {
        int len = min(B, (int)rem.size() - base);
        for (int t = 0; t < len * 2; t++) {
            int u = rem[base + rng() % len];
            int v = rem[base + rng() % len];
            int tp = rng() % 3;
            if (tp == 0) edges.emplace_back(u, 'A', v, 'A');
            else if (tp == 1) edges.emplace_back(u, 'B', v, 'B');
            else edges.emplace_back(u, 'B', v, 'A');
        }
    }
    shuffle(edges.begin(), edges.end(), rng);
    for (int i = 0; cnt < m; i++) {
        auto [u, c1, v, c2] = edges[i % edges.size()];
        cout << u << " " << c1 << " " << v << " " << c2 << "\n";
        cnt++;
    }
    return 0;
}
