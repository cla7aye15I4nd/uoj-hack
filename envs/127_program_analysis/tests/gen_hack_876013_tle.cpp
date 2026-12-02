#include <iostream>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const int T = 8;
    const int N = 100000;
    const int P = 202409;
    const int K = 4940;
    cout << T << '\n';
    for (int tc = 0; tc < T; ++tc) {
        cout << N << '\n';
        for (int k = 1; k <= K; ++k) {
            cout << (k * P) << ' ' << (k * P) << " 1\n";
        }
        for (int i = K; i < N; ++i) {
            cout << P << ' ' << (2 * P) << " 1\n";
        }
    }
    return 0;
}
