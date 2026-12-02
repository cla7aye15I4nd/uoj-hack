// Hack #11970
// i think u can't hack me
// hahahahaha

#pragma GCC optimize(2)
#include <bits/stdc++.h> 
#include <tr1/unordered_map>
#include <ext/pb_ds/hash_policy.hpp>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;

const int N = 1e6 + 500, magic1 = 114514, magic2 = 1e9+9;
typedef long long ll;
int fa[N], n;
inline void init(int n){for (int i=0; i<=n; i++) fa[i] = i;}
int fnd(int x){return (fa[x] == x) ? x : fa[x] = fnd(fa[x]);}
void merge(int u, int v){fa[fnd(u)] = fnd(v);}
struct Int_Hasher {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
struct pool
{
	__gnu_pbds :: gp_hash_table<int, int, Int_Hasher> pol;
	int cc = 0;
	int get(int x)
	{
		auto ptr = pol.find(x);
		if (ptr == pol.end()){pol[x] = ++cc; return cc;}
		else return ptr -> second;
	}
}T;
void _()
{
	init(1e6);
	scanf("%d", &n);
	vector<pair<int, int> > query;
	for (int u, v, opt, i = 0; i<n; i++)
	{
		scanf("%d%d%d", &u, &v, &opt);
		if (opt == 1)
		{
			int U = T.get(u), V = T.get(v);
			merge(U, V);
		}
		else query.push_back(make_pair(u, v));
	}
	for (auto x : query)
	{
		int u = x.first, v = x.second, U = T.get(u), V = T.get(v);
		if (fnd(U) == fnd(V)){puts("NO"); return ;} 
	} puts("YES");
}
int main()
{
	int T; scanf("%d", &T);
	while (T--) _(); // solve
	return 0;
}
