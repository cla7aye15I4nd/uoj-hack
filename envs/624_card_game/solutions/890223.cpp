#include <bits/stdc++.h>
using namespace std;
const int _ = 1e6 + 5;

int n, m, a[_], b[_], cnt0 = 0, cnt1 = 0, ans = 2e9; // cnt0存两面都不在区间内的牌数，cnt1存反面在正面不在区间内的牌数
pair<int, int> c[_ * 2];
bool iq[_ * 2];

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  cin >> n >> m;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= n; i++)
    cin >> b[i];
  for (int i = 1; i <= n; i++)
    c[i].first = a[i];
  for (int i = 1; i <= n; i++)
    c[i + n].first = b[i];
  for (int i = 1; i <= n * 2; i++)
    c[i].second = i;
  sort(c + 1, c + 1 + n * 2);
  cnt0 = n;
  int l = 1;
  for (int r = 1; r <= n * 2; r++)
  {
    iq[c[r].second] = 1;
    if (c[r].second > n)
    {
      if (iq[c[r].second - n] == 0)
      {
        ++cnt1;
        --cnt0;
      }
    }
    else
    {
      if (iq[c[r].second + n] == 0)
        --cnt0;
      else
        --cnt1;
    }
    if (cnt0 || cnt1 > m)
      continue;
    while (cnt0 == 0 && cnt1 <= m)
    {
      iq[c[l].second] = 0;
      if (c[l].second > n)
      {
        if (iq[c[l].second - n] == 0)
        {
          --cnt1;
          ++cnt0;
        }
      }
      else
      {
        if (iq[c[l].second + n] == 0)
          ++cnt0;
        else
          ++cnt1;
      }
      ++l;
    }
    --l;
    iq[c[l].second] = 1;
    if (c[l].second > n)
    {
      if (iq[c[l].second - n] == 0)
      {
        ++cnt1;
        --cnt0;
      }
    }
    else
    {
      if (iq[c[l].second + n] == 0)
        --cnt0;
      else
        --cnt1;
    }
    if (cnt0 == 0 && cnt1 <= m)
      ans = min(ans, c[r].first - c[l].first);
  }
  cout << ans << "\n";
  return 0;
}
