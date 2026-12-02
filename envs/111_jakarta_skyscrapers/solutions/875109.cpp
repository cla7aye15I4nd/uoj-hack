#include <bits/stdc++.h>
using namespace std;

int n, m, cnt, cnt2, a[30001], b[30001];
vector<int> e[30001];
bitset<30001> c[30001];

int main() {
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= m; i++) {
		scanf("%d%d", &a[i], &b[i]);
		e[a[i]].push_back(b[i]);
	}
	deque<tuple<int, int, int>> q;
	q.push_back({a[1], b[1], 0});
	while (!q.empty()) {
		auto [x, y, dis] = q.front();
		q.pop_front();
		if (x == a[2] && y == b[2]) {
			printf("%d", dis);
			return 0;
		}
		if (c[x][y])
			continue;
		c[x][y] = true;
		if (!c[x][0])
			q.push_front({x, 0, dis});
		if (!y)
			for (auto z : e[x])
				q.push_front({x, z, dis});
		if (x >= y && !c[x - y][y])
			q.push_back({x - y, y, dis + 1});
		if (x + y < n && !c[x + y][y])
			q.push_back({x + y, y, dis + 1});
	}
	printf("-1");
}
