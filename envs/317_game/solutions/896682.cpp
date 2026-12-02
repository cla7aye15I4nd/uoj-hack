#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

using i128 = __int128;
using u128 = unsigned __int128;

#ifdef LOCAL
mt19937_64 mrand(0xacacacacacacacacULL);
#else
mt19937_64 mrand((u64)random_device{}() << 32 ^ random_device{}() ^
	chrono::high_resolution_clock::now().time_since_epoch().count());
#endif
template<class T = i64,class T2>T rnd(T l,T2 r){
return uniform_int_distribution<T>(l,r)(mrand);}

int main (){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);

	int n,d,m;
	cin >> n >> d;

	string s;
	cin >> s;

	vector<int> a(n + 1),c;
	int top = 0;

	for (auto i:s){
		if (i == 'x'){
			c.push_back(++top);
			continue;
		}
		a[++top] = i - 'a';
	}

	cin >> m;
	vector<array<int,4>> lmt;

	for (;m--;){
		int x,y;
		char a,b;
		cin >> x >> a >> y >> b;
		lmt.push_back({x,a - 'A',y,b - 'A'});
	}

//	for (int T = pow(3,d) / (1 << d) * 4 + 1.1;T--;){
	for (constexpr int tlmt = CLOCKS_PER_SEC * 1.98;clock() < tlmt;){
		for (auto j:c)
			a[j] = rnd(0,2);
/*		for (int i = 1;i <= n;i++)
			cout << (char)(a[i] + 'A');
		cout << '\n';//*/

		vector<vector<int>> lmts(n + 1 << 1);

		auto limit = [&](int x,int r1,int y,int r2){
//			cout << x << ' ' << r1 << ' ' << y << ' ' << r2 << '\n';
//			cout << (x << 1 | r1) << ' ' << (y << 1 | r2) << '\n';
//			cout << (y << 1 | !r2) << ' ' << (x << 1 | !r1) << '\n';
			lmts[x << 1 | r1].push_back(y << 1 | r2);
			lmts[y << 1 | !r2].push_back(x << 1 | !r1);
		};

		for (auto [x,A,y,B]:lmt)
			if (a[x] != A&&a[y] == B)
				limit(x,(A != (a[x]?0:1)),x,(A == (a[x]?0:1)));
			else if (a[x] != A)
				limit(x,(A != (a[x]?0:1)),y,(B != (a[y]?0:1)));

		vector<int> c(n + 1 << 1),s(n + 1 << 1),ld(n + 1 << 1),stk,vis;
		vector<vector<int>> scc;
		int top = 0;

		auto tarjan = [&](auto &&self,int x) -> void {
			c[x] = s[x] = ++top;
			stk.push_back(x);

			for (auto i:lmts[x]){
				if (!c[i]) self(self,i);
				if (!ld[i]) s[x] = min(s[x],s[i]);
			}

			if (c[x] == s[x]){
				scc.emplace_back();
				vis.push_back(0);
				for (;;){
					int v = stk.back();
					stk.pop_back();
					ld[v] = scc.size() - 1;
					scc.back().push_back(v);
					if (v == x) break;
				}
			}
		};

		for (int i = 1;i < n + 1 << 1;i++)
			if (!c[i])
				tarjan(tarjan,i);

/*		for (auto i:scc){
			for (auto j:i)
				cout << j << ' ';
			cout << '\n';
		}//*/

		goto pre;
		nxt: continue;
		pre:
		for (int i = 1;i <= n;i++)
			if (ld[i << 1] == ld[i << 1 | 1])
				goto nxt;

		for (int i = 1;i <= n;i++)
			cout << (char)((ld[i << 1] > ld[i << 1 | 1]?(a[i] == 2?1:2):(a[i]?0:1)) + 'A');

		return 0;
	}

	cout << "-1";
}
