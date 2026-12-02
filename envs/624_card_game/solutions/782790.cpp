#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define ll long long
#define pii pair<ll, ll>
// #define endl "\n"
struct node {
  int value, index;
  bool face;
  bool operator<(const node &comp) const { return value < comp.value; }
};

ll card[1100000];

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);
  ll n = 0, m;
  // if (freopen("input.in", "r", stdin)) {
  //   n += 0;
  // }
  cin >> n >> m;
  vector<node> v;
  for (int i = 0; i < n; i++) {
    int a;
    cin >> a;
    node e;
    e.value = a;
    e.index = i;
    e.face = 1;
    v.pb(e);
  }
  for (int i = 0; i < n; i++) {
    int a;
    cin >> a;
    node e;
    e.value = a;
    e.index = i;
    e.face = 0;
    v.pb(e);
  }
  n *= 2;
  sort(v.begin(), v.end());
  int r = n - 1;
  int cnt = 0;
  int ans = v[r].value - v[0].value;
  for (; r >= 0; r--) {
    if (card[v[r].index] or (cnt == m and v[r].face)) {
      break;
    }
    card[v[r].index]++;
    cnt += v[r].face;
  }
  for (int l = 0; l < n; l++) {
    ans = min(ans, v[r].value - v[l].value);
    card[v[l].index]++;
    cnt += v[l].face;
    while (r < n and (cnt > m or card[v[l].index] == 2)) {
      r++;
      card[v[r].index]--;
      cnt -= v[r].face;
    }
    if (r >= n) {
      break;
    }
  }
  cout << ans << endl;
}
