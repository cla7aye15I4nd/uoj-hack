// Problem: P3825 [NOI2017] 游戏
// Contest: Luogu
// URL: https://www.luogu.com.cn/problem/P3825
// Memory Limit: 512 MB
// Time Limit: 2000 ms
// 
// Powered by CP Editor (https://cpeditor.org)

#include <bits/stdc++.h> 
#define pb push_back
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128; 
using namespace std;
bool ST;

const int N = 1e5 + 5;

struct node{int u,s,v,t;}E[N];

int n,m,q,dfn[N],low[N],dnt,stk[N],top,ins[N],scc[N],cnt,ans[N],typ[N],o = 0;
vector<int> G[N],pos;

int rev(int u){return u > n ? u - n : u + n;}

void Tarjan(int u){
	dfn[u] = low[u] = ++dnt;
	stk[++top] = u,ins[u] = 1,stk[top + 1] = 0;
	for (auto v : G[u]){
		if (!dfn[v]){
			Tarjan(v);
			low[u] = min(low[u],low[v]);
		}else if (ins[v]) low[u] = min(low[u],dfn[v]);
	}if (dfn[u] == low[u]){
		++cnt;
		while (stk[top + 1] != u){
			int v = stk[top--];
			ins[v] = 0,scc[v] = cnt;
		}
	}
}

int get(int i,int x){
	if (!typ[i]) return x - 1;
	if (typ[i] == 1) return (!x ? x : x - 1);
	return x;
}

int teg(int i,int x){
	if (!typ[i]) return x + 1;
	if (typ[i] == 1) return (x ? x + 1 : x);
	return x;
}

bool check(){
	cnt = dnt = top = 0;
	for (int i = 1;i <= n + n;++i) G[i].clear(),dfn[i] = ins[i] = stk[i] = 0;
	for (int i = 1;i <= q;++i){
		int u = E[i].u,s = E[i].s;
		int v = E[i].v,t = E[i].t;
		if (typ[u] == s) continue;
		if (typ[v] == t) G[u + get(u,s) * n].pb(rev(u + get(u,s) * n));
		else{
			u = u + get(u,s) * n,v = v + get(v,t) * n;
			G[u].pb(v),G[rev(v)].pb(rev(u));
		}
	}for (int i = 1;i <= n + n;++i) if (!dfn[i]) Tarjan(i);
	for (int i = 1;i <= n;++i) if (scc[i] == scc[i + n]) return 0;
	o = 1;
	for (int i = 1;i <= n;++i){
		ans[i] = teg(i,scc[i] < scc[i + n] ? 0 : 1);
	}return 1;
}

bool ED; 
signed main(){
	ios_base::sync_with_stdio(false); cin.tie(0);
	mt19937 rnd(time(0));
    
    cin >> n >> m;
    string s;cin >> s;
    for (int i = 1;i <= n;++i){
    	if (s[i - 1] == 'x') pos.pb(i),typ[i] = 4;
    	else typ[i] = s[i - 1] - 'a';
    }cin >> q;
    for (int i = 1;i <= q;++i){
    	int u,v,x,y;char s,t;
    	cin >> u >> s >> v >> t;
    	x = s - 'A',y = t - 'A';
    	E[i] = {u,x,v,y};
    }for (int _ = 0;_ < 200;++_){
    	for (int i = 0;i < m;++i){
    		typ[pos[i]] = rnd() % 3;
    	}if (check()) break;
    }if (!o) cout << "-1",exit(0);
    for (int i = 1;i <= n;++i) cout << char(ans[i] + 'A');
    
    cerr << "\ntime used: " << 1.0 * clock() / CLOCKS_PER_SEC * 1000 << "ms";
    cerr << "\nmemory used: " << abs(&ST - &ED) / 1024.0 / 1024.0 << " MB";
    return 0;
}

