#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define Fast_IO ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);

using namespace std;

int _;
int n;
int cnt[15];
unordered_map<ull, int> mp;

int get(int x) {
	if (x == 0) return -1;
	if (x >= 3 && x <= 13) return x - 3;
	if (x == 1) return 11;
	if (x == 2) return 12;
	return -1;
}

ull turn() {
	ull key = 0;
	for (int i = 0; i < 15; i++) {
		key = key * 5 + cnt[i];
	}
	return key;
}

int dfs() {
	ull state = turn();
	auto it = mp.find(state);
	if (it != mp.end()) return it->second;
	
	int first = -1;
	for (int i = 0; i < 15; i++) {
		if (cnt[i]) {
			first = i;
			break;
		}
	}
	
	if (first == -1) return 0;
	int ans = n;
	auto Try = [&](const array<int, 15>& need) {
		if (need[first] == 0) return ;
		for (int i = 0; i < 15; i++) {
			if (need[i] > cnt[i]) return ;
		}
		for (int i = 0; i < 15; i++) {
			cnt[i] -= need[i];
		}
		ans = min(ans, 1 + dfs());
		for (int i = 0; i < 15; i++) {
			cnt[i] += need[i];
		}
		return ;
	};
	
	array<int, 15> need;
	//????
	for (int i = 0; i < 15; i++) {
		if (cnt[i] >= 1) {
			need.fill(0);
			need[i] = 1;
			Try(need);
		}
		if (cnt[i] >= 2) {
			need.fill(0);
			need[i] = 2;
			Try(need);
		}
		if (cnt[i] >= 3) {
			need.fill(0);
			need[i] = 3;
			Try(need);
		}
		if (cnt[i] >= 4) {
			need.fill(0);
			need[i] = 4;
			Try(need);
		}
	} 
	
	//??? 
	for (int san = 0; san < 13; san++) {
		if (cnt[san] < 3) continue;
		for (int yi = 0; yi < 15; yi++) {
			if (cnt[yi] == 0) continue;
			if (san == yi) continue;
			need.fill(0);
			need[yi] = 1;
			need[san] = 3;
			Try(need);
		}
	}
	//???
	for (int san = 0; san < 13; san++) {
		if (cnt[san] < 3) continue;
		for (int er = 0; er < 15; er++) {
			if (cnt[er] < 2) continue;
			if (san == er) continue;
			need.fill(0);
			need[er] = 2;
			need[san] = 3;
			Try(need);
		}
	} 
	//???? 
	for (int si = 0; si < 13; si++) {
		if (cnt[si] < 4) continue;
		for (int x = 0; x < 15; x++) {
			if (x == si) continue;
			if (cnt[x] < 1) continue;
			for (int y = x; y < 15; y++) {
				if (y == si) continue;
				if (cnt[y] < 1) continue;
				need.fill(0);
				need[si] = 4;
				need[x]++, need[y]++;
				Try(need);
			}
		}
	}
	//???? 
	for (int si = 0; si < 13; si++) {
		if (cnt[si] < 4) continue;
		for (int x = 0; x < 13; x++) {
			if (x == si) continue;
			if (cnt[x] < 2) continue;
			for (int y = x; y < 13; y++) {
				if (y == si) continue;
				if (cnt[y] < 2) continue;
				if (x == y) {
					if (cnt[x] < 4) continue;
					need.fill(0);
					need[si] = 4;
					need[x] = 4;
					Try(need);
				}
				else {
					need.fill(0);
					need[si] = 4;
					need[x] = 2;
					need[y] = 2;
					Try(need);
				}
			}
		}
	}
	//???
	for (int len = 5; len <= 12; len++) {
		for (int st = 0; st + len <= 12; st++) {
			bool flag = true;
			need.fill(0);
			for (int i = st; i < st + len; i++) {
				need[i] = 1;
				if (cnt[i] < 1) {
					flag = false;
					break;
				}
			}
			if (flag) Try(need);
		}
	}
	//???
	for (int len = 3; len <= 11; len++) {
		for (int st = 0; st + len <= 12; st++) {
			need.fill(0);
			bool flag = true;
			for (int i = st; i < st + len; i++) {
				need[i] = 2;
				if (cnt[i] < 2) {
					flag = false;
					break;
				}
			}
			if (flag) Try(need);
		}
	} 
	//???
	for (int len = 2; len <= 7; len++) {
		for (int st = 0; st + len <= 12; st++) {
			need.fill(0);
			bool flag = true;
			for (int i = st; i < st + len; i++) {
				need[i] = 3;
				if (cnt[i] < 3) {
					flag = false;
					break;
				}
			}
			if (flag) Try(need);
		}
	} 
	
	if (cnt[13] >= 1 && cnt[14] >= 1) {
		need.fill(0);
		need[13] = 1;
		need[14] = 1;
		Try(need);
	}
	mp[state] = ans;
	return ans;
}

void solve() {
	memset(cnt, 0, sizeof cnt);
	mp.clear();
	for (int i = 1, a, b; i <= n; i++) {
		scanf("%d%d", &a, &b);
		if (a == 0) {
			if (b == 1) cnt[13]++;
			else cnt[14]++;
		}
		else cnt[get(a)]++;
	}
	printf("%d\n", dfs());
}

int main() {
	scanf("%d%d", &_, &n);
	for (; _--; solve());
	return 0;
}
