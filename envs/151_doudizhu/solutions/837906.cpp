//[NOIP2015 ???] ??? ???*
#include <bits/stdc++.h>
using namespace std;

int read() {
	int f = 1, x = 0; char ch = getchar();
	while (ch < '0' || ch > '9') { if (ch == '-') {f = -1;} ch = getchar();}
	while (ch >= '0' && ch <= '9') {x = x * 10 + ch - '0'; ch = getchar();}
	return f * x;
}

int T = read(), n = read();
int c[16];
int ans;
int cl[101][30], cs[10000], top = 0;

inline void dfs(int x) {
	int m = 1;
	if (x >= ans) return;
	int k = 0;
	for (register int i = 3 ; i <= 14 ; ++i) {
		if (!c[i]) k = 0;
		else k++;
		if (k >= 5) {
			for (register int j = i - k + 1 ; j <= i ; ++j) --c[j];
			m = 0;
			dfs(x + 1);
			for (register int j = i - k + 1 ; j <= i ; ++j) ++c[j];
		}
	}
	k = 0;
	for (register int i = 3 ; i <= 14 ; ++i) {
		if (c[i] <= 1) k = 0;
		else k++;
		if (k >= 3) {
			for (register int j = i - k + 1 ; j <= i ; ++j) ----c[j];
			m = 0;
			dfs(x + 1);
			for (register int j = i - k + 1 ; j <= i ; ++j) ++++c[j];
		}
	}
	k = 0;
	for (register int i = 3 ; i <= 14 ; ++i) {
		if (c[i] <= 2) k = 0;
		else ++k;
		if (k >= 2) {
			for (register int j = i - k + 1 ; j <= i ; ++j) ------c[j];
			m = 0;
			dfs(x + 1);
			for (register int j = i - k + 1 ; j <= i ; ++j) ++++++c[j];
		}
	}
	for (int i = 2 ; i <= 14 ; i++) {
		if (c[i] >= 3) {
			------c[i];
			for (register int j = 2 ; j <= 15 ; ++j) {
				if (!c[j] || i == j) continue;
				--c[j];
				m = 0;
				dfs(x + 1);
				++c[j];
			}
			for (register int j = 2 ; j <= 14 ; ++j) {
				if (c[j] <= 1 || i == j) continue;
				----c[j];
				m = 0;
				dfs(x + 1);
				++++c[j];
			}
			++++++c[i];
		}
		if (c[i] == 4) {
			c[i] = 0;
			for (register int j = 2 ; j <= 15 ; ++j) {
				if (!c[j]) continue;
				--c[j];
				for (register int k = j ; k <= 15 ; ++k) {
					if (!c[k]) continue;
					--c[k];
					m = 0;
					dfs(x + 1);
					++c[k];
				}
				++c[j];
			}
			for (register int j = 2 ; j <= 14 ; ++j) {
				if (c[j] <= 1) continue;
				----c[j];
				for (register int k = j ; k <= 14 ; ++k) {
					if (c[k] <= 1) continue;
					----c[k];
					m = 0;
					dfs(x + 1);
					++++c[k];
				}
				++++c[j];
			}
			c[i] = 4;
		}
	}
	if (m) {
		for (register int i = 2 ; i <= 15 ; ++i)
			if (c[i]) ++x;
		ans = min(ans, x);
	}
}

int main() {
	for ( ; T-- ; ) {
		ans = 1 << 5;
		memset(c, 0, sizeof(c));
		for (register int i = 1 ; i <= n ; ++i) {
			int a = read();
			read();
			if (a == 0) ++c[15];
			else if (a == 1) ++c[14];
			else ++c[a];
		}
		int ok2 = 0;
		for (int i = 1 ; i <= top ; i++) {
			int ok = 1;
			for (int j = 1 ; j <= 15 ; j++)
				if (c[j] != cl[i][j]) ok = 0;
			if (ok) {
				ok2 = i;
				printf("%d\n", cs[ok2]);
				break;
			}
		}
		if (!top || !ok2) {
			dfs(0);
			cs[++top] = ans;
			for (int i = 1 ; i <= 15 ; i++) cl[top][i] = c[i];
			printf("%d\n", ans);
		}
	}
	return 0;
}
