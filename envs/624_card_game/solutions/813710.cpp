#include <algorithm>
#include <iostream>
using namespace std;
const int inf = 0x3f3f3f3f;
const int N = 1e6 + 5;
int n, m, ans = inf;
struct Card {
    int id, v, f;
} a[N << 1];
int b[N];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        a[i].id = i;
        a[i].f = 0;
        cin >> a[i].v;
    }
    for (int i = 1; i <= n; i++) {
        a[i + n].id = i;
        a[i + n].f = 1;
        cin >> a[i + n].v;
    }
    sort(a + 1, a + n * 2 + 1,
         [](const Card &x, const Card &y) { return x.v < y.v; });
    int r = 0, tot = 0, cnt = n;
    for (int l = 1; l <= n * 2; l++) {
        while (r < n * 2 && (tot < n || cnt > m)) {
            if (b[a[r + 1].id] == 0)
                tot++;
            if (b[a[r + 1].id] & 1)
                cnt++;
            b[a[r + 1].id] |= (1 << a[r + 1].f);
            if (b[a[r + 1].id] & 1)
                cnt--;
            r++;
        }
        if (tot < n || cnt > m)
            break;
        ans = min(ans, a[r].v - a[l].v);
        if (b[a[l].id] & 1)
            cnt++;
        b[a[l].id] ^= (1 << a[l].f);
        if (b[a[l].id] & 1)
            cnt--;
        if (b[a[l].id] == 0)
            tot--;
    }
    cout << ans << "\n";
    return 0;
}
