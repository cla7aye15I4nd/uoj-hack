#include<bits/stdc++.h>

namespace DEBUG {
	using namespace std;
	inline void cerr_out(){cerr<<'\n';}
	template<typename Head,typename... Tail>
	inline void cerr_out(Head H,Tail... T){cerr<<' '<<H,cerr_out(T...);}
	void debug_out() { cerr << '\n'; }
	template <typename Head, typename... Tail>
	void debug_out(Head H, Tail... T) { cerr << ' ' << H, debug_out(T...); }
#define debug(...) cerr << '[' << #__VA_ARGS__ << "]:", debug_out(__VA_ARGS__)
} using namespace DEBUG;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<int,int> pii;
// #define getchar() (S==T&&(T=(S=B)+fread(B,1,1<<15,stdin),S==T)?EOF:*S++)
namespace get_out
{
	using namespace std;
	char B[1<<15],*S=B,*T=B;
	char op;
	inline void read_(short &x)
	{
		x=0;
		short fi(1);
		op=getchar();
		while((op<'0'||op>'9')&&op!='-') op=getchar();
		if(op=='-') op=getchar(),fi=-1;
		while(op>='0'&&op<='9') x=(x<<1)+(x<<3)+(op^48),op=getchar();
		x*=fi;
		return;
	}
	inline void read_(int &x)
	{
		x=0;
		int fi(1);
		op=getchar();
		while((op<'0'||op>'9')&&op!='-') op=getchar();
		if(op=='-') op=getchar(),fi=-1;
		while(op>='0'&&op<='9') x=(x<<1)+(x<<3)+(op^48),op=getchar();
		x*=fi;
		return;
	}
	inline void read_(long long &x)
	{
		x=0;
		int fi(1);
		op=getchar();
		while((op<'0'||op>'9')&&op!='-') op=getchar();
		if(op=='-') op=getchar(),fi=-1;
		while(op>='0'&&op<='9') x=(x<<1)+(x<<3)+(op^48),op=getchar();
		x*=fi;
		return;
	}
	inline void read_(double &x)
	{
		x=0.0;
		float fi(1.0),sm(0.0);
		op=getchar();
		while((op<'0'||op>'9')&&op!='-') op=getchar();
		if(op=='-') op=getchar(),fi=-1.0;
		while(op>='0'&&op<='9') x=(x*10.0)+(op^48),op=getchar();
		if(op=='.') op=getchar();
		int rtim=0;
		while(op>='0'&&op<='9') sm=(sm*10.0)+(op^48),++rtim,op=getchar();
		while(rtim--) sm/=10.0;
		x+=sm,x*=fi;
		return;
	}
	inline void read_(string &s)
	{
		char c(getchar());
		s="";
		while(!isgraph(c)&&c!=EOF) c=getchar();
		for(;isgraph(c);c=getchar()) s+=c;
	}
	inline void read_(char &c)
	{
		for(c=op;c==' '||c=='\n'||c=='\r'||c=='\t';c=getchar());
		op=c;
	}

	template<typename Head,typename ...Tail>
	inline void read_(Head& h,Tail&... t)
	{read_(h),read_(t...);}

	inline void write_(){}
	inline void postive_write(unsigned x)
	{
		if(x>9) postive_write(x/10);
		putchar(x%10|'0');
	}
	inline void postive_write(unsigned long long x)
	{
		if(x>9) postive_write(x/10);
		putchar(x%10|'0');
	}
	inline void postive_write(int x)
	{
		if(x>9) postive_write(x/10);
		putchar(x%10|'0');
	}
	inline void postive_write(long long x)
	{
		if(x>9) postive_write(x/10);
		putchar(x%10|'0');
	}
	inline void postive_write(short x)
	{
		if(x>9) postive_write(x/10);
		putchar(x%10|'0');
	}
	inline void write_(const char* ss) {while(*ss) putchar(*ss++);}
	inline void write_(char c) {putchar(c);}
	inline void write_(string s) {for(unsigned i=0;i<s.size();++i) putchar(s[i]);}
	inline void write_(short x)
	{
		if(x<0) putchar('-'),postive_write(-x);
		else postive_write(x);
	}
	inline void write_(int x)
	{
		if(x<0) x=-x,putchar('-');
		postive_write(x);
	}
	inline void write_(long long x)
	{
		if(x<0) x=-x,putchar('-');
		postive_write(x);
	}
	inline void write_(unsigned x) {postive_write(x);}
	inline void write_(ull x) {postive_write(x);}

	template<typename Head,typename ...Tail>
	inline void write_(Head h,Tail ...t) {write_(h),write_(t...);}
}
using get_out::read_;
using get_out::write_;

const int FO = 1, FI = 2; //type of flower
const int N = 505, M = 8005;

std::vector<int> e[N];
int match[N], rt[N], aux[N], parent[N], lab[N];
int n, m;
int aux_time = -1;

void clear() {
  for(int i = 0; i < n; i ++) {
    e[i].clear();
    match[i] = -1;
    rt[i] = 0;
    aux[i] = -1;
    parent[i] = -1;
    lab[i] = 0;
  }
  aux_time = -1;
}

void augment(int v) {
  while(v != -1) {
    int parent_v = parent[v];
    int next_v = match[parent[v]];
    match[parent_v] = v;
    match[v] = parent[v];
    v = next_v;
  }
}

std::queue<int> q;

int lca(int u, int v);
void blossom(int u, int v, int a);

bool bfs(int root) {
  while(!q.empty()) q.pop();
  for(int i = 0; i < n; i ++) {
    lab[i] = -1;
    rt[i] = i;
  }

  q.push(root);
  lab[root] = FO;
  while(!q.empty()) {
    int u = q.front();
    q.pop();
    for(int v : e[u]) {
      if(lab[v] == -1) {
        lab[v] = FI;
        parent[v] = u;
        if(match[v] == -1) {
          augment(v);
          return true;
        } //find an augment path
        else {
          lab[match[v]] = FO;
          q.push(match[v]);
        } //expand the augment path
      }
      else if(lab[v] == FO && rt[u] != rt[v]) {
        int a = lca(rt[u], rt[v]);
        blossom(u, v, a);
        blossom(v, u, a);
      } //find an odd circle
    }
  }
  return false;
}

int lca(int u, int v) {
  aux_time ++;
  while(1) {
    if(u != -1) {
      if(aux[u] == aux_time) {
        return u;
      }
      aux[u] = aux_time;
      if(match[u] == -1) {
        u = -1;
      }
      else {
        u = rt[parent[match[u]]];
      }
    }
    std::swap(u, v);
  }
}

void blossom(int u, int v, int a) {
  while(rt[u] != a) {
    parent[u] = v;
    v = match[u];
    if(lab[v] == FI) {
      lab[v] = FO;
      q.push(v);
    }
    rt[u] = rt[v] = a;
    u = parent[v];
  }
}

void add_edge(int x, int y) {
  e[x].emplace_back(y);
  e[y].emplace_back(x);
}

void init() {
  read_(n, m);
  clear();
  for(int i = 1, u, v; i <= m; i ++) {
    read_(u, v);
    add_edge(u - 1, v - 1);
  }
  for(int i = 0; i < n; i ++) {
    if(match[i] != -1) {
      continue;
    }
    for(int j : e[i]) {
      if(match[j] == -1) {
        match[j] = i;
        match[i] = j;
        break;
      }
    }
  }
}

void solve() {
  init();
  for(int i = 0; i < n; i ++) {
    if(match[i] == -1) {
      bfs(i);
    }
  }
  int ans = 0;
  for(int i = 0; i < n; i ++) {
    if(match[i] != -1) {
      ans ++;
    }
  }
  ans /= 2;
  std::cout << ans << '\n';
  for(int i = 0; i < n; i ++) {
    std::cout << match[i] + 1 << ((i == n - 1) ? '\n' : ' ');
  }
}

signed main() {
  solve();
  return 0;
}
