#include <iostream>
#include <vector>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int N = 30000;
    const int S = 29999;
    const int T = 29998;
    vector<pair<int,int>> doges;
    doges.push_back({S, S});
    doges.push_back({T, S});
    doges.push_back({S, 2});
    doges.push_back({0, 1});
    for (int d = 1; d <= 9998; ++d) {
        int b_src = S - 2 * d;
        int b_dst = d;
        int jump = b_src - b_dst;
        if ((T - b_src) % jump == 0) continue;
        doges.push_back({b_src, jump});
        doges.push_back({b_dst, 1});
    }
    cout << N << ' ' << doges.size() << '\n';
    for (auto &e : doges) {
        cout << e.first << ' ' << e.second << '\n';
    }
    return 0;
}
