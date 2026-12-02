#include <cstdio>
#include <queue>
#include <vector>
#include <cstring>
#include <utility>
#include <bitset>
#include <algorithm>
#include <map>
#define fi first
#define se second
using namespace std;
using ll=long long;
using u64=unsigned long long;
template<class T> using heap=priority_queue<T,vector<T>,greater<T>>;
const int N=50,M=1500,K=100;
int n,m,s,t,k;
struct InputEdge {
	int u,v,w;
} ie[300005];
namespace sub0 {
	vector<pair<int,int>> e[N+2];
	int w[M+2];
	int vis[N+2],tag;
	void dfs(int u,int sta) {
		if(vis[u]==tag) return ;
		vis[u]=tag;
		for(auto [v,id] : e[u])
			if(!(sta>>id&1))
				dfs(v,sta);
	}
	void solve() {
		for(int i=0; i<m; ++i) {
			w[i]=ie[i+1].w;
			e[ie[i+1].u].emplace_back(ie[i+1].v,i);
		}
		vector<ll> ans;
		for(int i=0; i<1<<m; ++i) {
			++tag;
			dfs(s,i);
			if(vis[t]!=tag) {
				ll sum=0;
				for(int j=0; j<m; ++j) if(i>>j&1) sum+=w[j];
				ans.push_back(sum);
			}
		}
		sort(ans.begin(),ans.end());
		if(ans.size()>k) ans.resize(k);
		for(auto i : ans) printf("%lld\n",i);
		if(ans.size()<k) printf("-1\n");
	}
}
namespace sub1 {
	const int N=3e5;
	int cnt,a[N+2],b[N+2];
	pair<int,int> c[N+2];
	void solve() {
		for(int i=1; i<=m; ++i) {
			auto [u,v,w]=ie[i];
			a[v]=w,b[u]=w;
		}
		ll cur=0;
		for(int i=1; i<=n; ++i) if(i!=s&&i!=t) {
			if(a[i]>b[i]) swap(a[i],b[i]);
			cur+=a[i];
			c[++cnt]={b[i]-a[i],b[i]};
		}
		sort(c+1,c+cnt+1);
		heap<pair<ll,pair<int,int>>> Q;
		vector<ll> ans;
		ans.emplace_back(cur);
		Q.emplace(cur+c[1].fi,make_pair(1,1));
		for(; Q.size()&&ans.size()<k; ) {
			auto [x,u]=Q.top();
			Q.pop();
			ans.push_back(x);
			if(u.se==1) {
				Q.emplace(x+c[u.fi].se-c[u.fi].fi,make_pair(u.fi,2));
				if(u.fi<cnt) {
					Q.emplace(x-c[u.fi].fi+c[u.fi+1].fi,make_pair(u.fi+1,1));
					Q.emplace(x+c[u.fi+1].fi,make_pair(u.fi+1,1));
				}
			} else if(u.fi<cnt) {
				Q.emplace(x+c[u.fi+1].fi,make_pair(u.fi+1,1));
			}
		}
		for(auto i : ans) printf("%lld\n",i);
		if(ans.size()<k) printf("-1\n");
	}
}
namespace sub2 {
	const int inf=1<<30;
	struct Edge {
		int u,v,w;
	} eg[M+2];
	template<int N> struct NetFlow {
		int dep[N+2],cur[N+2];
		struct edge {
			int v,w,id;
		};
		vector<edge> e[N+2];
		void ins(int u,int v,int w) {
			e[u].push_back({v,w,e[v].size()});
			e[v].push_back({u,0,e[u].size()-1});
		}
		void init(int m) {
			for(int i=1; i<=m; ++i) e[i].clear();
		}
		bool bfs(int S,int T) {
			static int Q[N+2];
			memset(dep,-1,sizeof(dep));
			memset(cur,0,sizeof(cur));
			int *l=Q,*r=Q;
			*r++=S,dep[S]=0;
			for(; l!=r; ++l) {
				int u=*l;
				for(auto [v,w,id] : e[u])
					if(w&&dep[v]==-1) {
						dep[v]=dep[u]+1;
						*r++=v;
					}
			}
			return dep[T]!=-1;
		}
		int dfs(int u,int f,int T) {
			if(u==T) return f;
			int rem=f;
			for(int &i=cur[u]; i<e[u].size(); ++i) {
				auto &[v,w,id]=e[u][i];
				if(!w||dep[v]!=dep[u]+1) continue;
				int d=dfs(v,min(rem,w),T);
				w-=d,e[v][id].w+=d;
				rem-=d;
				if(!rem) break;
			}
			return f-rem;
		}
		int dinic(int S,int T,int f) {
			int rem=f;
			while(rem>0&&bfs(S,T)) rem-=dfs(S,rem,T);
			return f-rem;
		}
		inline bool check(int u,int v) {
			return dep[u]!=-1&&dep[v]==-1;
		}
	};
	NetFlow<N> nf,ng;
	struct Node {
		bitset<M+2> f,g;
		int val,id;
		void solve() {
			static bool bx[N+2],by[N+2];
			memset(bx,0,sizeof(bx));
			memset(by,0,sizeof(by));
			nf.init(n);
			val=0;
			for(int i=1; i<=m; ++i)
				if(f[i]) val+=eg[i].w;
				else if(g[i]) nf.ins(eg[i].u,eg[i].v,inf);
				else nf.ins(eg[i].u,eg[i].v,eg[i].w);
			val+=nf.dinic(s,t,inf);
			pair<int,int> ext(inf,-1);
			for(int i=1; i<=m; ++i) {
				if(f[i]||g[i]) continue;
				if(nf.check(eg[i].u,eg[i].v)) {
					if(!bx[eg[i].u]) {
						bx[eg[i].u]=1;
						ng=nf;
						ext=min(ext,make_pair(ng.dinic(s,eg[i].u,inf),i));
					}
					if(!by[eg[i].v]) {
						by[eg[i].v]=1;
						ng=nf;
						ext=min(ext,make_pair(ng.dinic(eg[i].v,t,inf),i));
					}
				} else
					ext=min(ext,make_pair(eg[i].w,i));
			}
			val+=ext.first,id=ext.second;
		}
	} ori;
	bool operator<(const Node &x,const Node &y) {
		return x.val>y.val;
	}
	void solve() {
		for(int i=1; i<=m; ++i) eg[i]={ie[i].u,ie[i].v,ie[i].w};
		priority_queue<Node> Q;
		nf.init(n);
		for(int i=1; i<=m; ++i) nf.ins(eg[i].u,eg[i].v,eg[i].w);
		vector<int> ans;
		ans.push_back(nf.dinic(s,t,inf));
		ori.solve();
		if(ori.val<inf) Q.emplace(ori);
		while(Q.size()&&ans.size()<k) {
			auto u=Q.top();
			Q.pop();
			ans.push_back(u.val);
			if(u.id==-1) continue;
			auto v=u;
			v.f.set(u.id);
			v.solve();
			if(v.val<inf) Q.emplace(v);
			v=u;
			v.g.set(u.id);
			v.solve();
			if(v.val<inf) Q.emplace(v);
		}
		for(auto i : ans) printf("%d\n",i);
		if(ans.size()<k) printf("-1\n");
	}
}
int main() {
	scanf("%d%d%d%d%d",&n,&m,&s,&t,&k);
	int maxw=0;
	for(int i=1; i<=m; ++i) scanf("%d%d%d",&ie[i].u,&ie[i].v,&ie[i].w),maxw=max(maxw,ie[i].w);
	if(m<=20) sub0::solve();
	else if(n>50||k>100||maxw>65536) sub1::solve();
	else sub2::solve();
	return 0;
}
