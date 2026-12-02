#include<bits/stdc++.h>
using namespace std;

const int N1=10,M1=20,K1=1e6,MK1=(1<<20);
const int N2=1.5e5,M2=3e5,K2=5e5;
const int N3=50,M3=1.5e3,K3=100;
const int N=N2,M=M2,K=K1;

int n,m,s,t,k;
int u0[M+5],v0[M+5],w0[M+5];

namespace tt1{
	int u[M1+5],v[M1+5],w[M1+5];
	
	int ans[MK1+5];
	int len_ans;
	vector<int> mp[N1+5];
	int fg[N1+5];

	int dfs2(int x){
		if(fg[x]==1){
			return 0;
		}
		if(x==t){
			return 1;
		}
		for(int i=0;i<mp[x].size();++i){
			if(dfs2(mp[x][i])==1){
				return 1;
			}
		}
		return 0;
	}

	int ck(){
		for(int i=1;i<=n;++i){
			fg[i]=0;
		}
		return dfs2(s);
	}

	void dfs(int x,int sm){
		if(x==m+1){
			if(ck()==0){
				++len_ans;
				ans[len_ans]=sm;
			}
			return;
		}
		dfs(x+1,sm+w[x]);
		mp[u[x]].push_back(v[x]);
		dfs(x+1,sm);
		mp[u[x]].pop_back();
		return;
	}

	void solve(){
		for(int i=1;i<=m;++i){
			u[i]=u0[i];
			v[i]=v0[i];
			w[i]=w0[i];
		}
		dfs(1,0);
		sort(ans+1,ans+len_ans+1);
		for(int i=1;i<=k;++i){
			if(i>len_ans){
				cout<<"-1\n";
				break;
			}
			cout<<ans[i]<<'\n';
		}
		return;
	}
}

namespace tt2{
	struct point_dui{
		int px,st;
		long long num;
	}dui[K2*3+5];
	int len_dui;

	bool cmp(int d1,int d2){
		return dui[d1].num<dui[d2].num;
	}

	void push_dui(point_dui pd){
		if(pd.px>n+1){
			return;
		}
		++len_dui;
		dui[len_dui]=pd;
		int z=len_dui;
		while(1){
			if(z>1 && cmp(z,z>>1)){
				swap(dui[z],dui[z>>1]);
				z>>=1;
			}
			else{
				break;
			}
		}
		return;
	}

	void pop_dui(){
		swap(dui[1],dui[len_dui]);
		--len_dui;
		int z=1;
		while((z<<1)<=len_dui){
			int nxt=(z<<1);
			if(nxt!=len_dui && cmp(nxt|1,nxt)){
				nxt|=1;
			}
			if(cmp(nxt,z)){
				swap(dui[z],dui[nxt]);
				z=nxt;
			}
			else{
				break;
			}
		}
		return;
	}

	long long a[N2+5],b[N2+5];
	int ck[2][N2+5];
	int id[N2+5];

	bool cmpid(int id1,int id2){
		if(b[id1]-a[id1]==b[id2]-a[id2]){
			return a[id1]<a[id2];
		}
		return b[id1]-a[id1]<b[id2]-a[id2];
	}

	int gid(int px){
		if(s<=px){
			--px;
		}
		if(t<=px){
			--px;
		}
		return px;
	}

	int solve(){
		for(int i=1;i<=m;++i){
			if((u0[i]==s)+(v0[i]==t)!=1){
				return 0;
			}
			if(u0[i]==s){
				a[gid(v0[i])]=w0[i];
				ck[0][gid(v0[i])]=1;
			}
			if(v0[i]==t){
				b[gid(u0[i])]=w0[i];
				ck[1][gid(u0[i])]=1;
			}
		}
		n-=2;
		for(int i=1;i<=n;++i){
			if(ck[0][i]==0 || ck[1][i]==0){
				n+=2;
				return 0;
			}
		}
		long long sa=0;
		for(int i=1;i<=n;++i){
			if(a[i]>b[i]){
				swap(a[i],b[i]);
			}
			sa+=a[i];
			id[i]=i;
		}
		sort(id+1,id+n+1,cmpid);
		push_dui({1,1,sa});
		for(int i=1;i<=k;++i){
			if(len_dui==0){
				cout<<"-1\n";
				break;
			}
			int px=dui[1].px,st=dui[1].st;
			long long val=dui[1].num;
			cout<<val<<'\n';
			pop_dui();
			if(st==1 && px!=n+1){
				push_dui({px,2,val+(b[id[px]]-a[id[px]])});
			}
			if(st==2){
				if(px!=n){
					push_dui({px+1,2,val+(b[id[px+1]]-a[id[px+1]])-(b[id[px]]-a[id[px]])});
					push_dui({px+1,2,val+(b[id[px+1]]-a[id[px+1]])});
				}
				push_dui({px+1,1,val+a[id[px]]});
			}
		}
		return 1;
	}
}

namespace tt3{
	int inf0,sw;
	
	struct flow{
		struct qqq{
			int px,w,nxt;
		}e[M3*2+5];
		int len;
		int st[N3+5],st2[N3+5];

		inline void init(){
			len=-1;
			for(int i=1;i<=n;++i){
				st[i]=-1;
			}
			return;
		}

		inline void ade(int u,int v,int w){
			++len;
			e[len]={v,w,st[u]};
			st[u]=len;
			++len;
			e[len]={u,0,st[v]};
			st[v]=len;
			return;
		}

		int dis[N3+5];
		int que[N3+5],hd,tl;

		inline int bfs(int nx,int sx,int tx){
			for(int i=1;i<=nx;++i){
				dis[i]=-1;
			}
			dis[sx]=1;
			que[0]=sx;
			hd=0;
			tl=1;
			while(dis[tx]==-1 && hd!=tl){
				int x=que[hd];
				++hd;
				for(int i=st[x];i!=-1;i=e[i].nxt){
					if(dis[e[i].px]==-1 && e[i].w!=0){
						dis[e[i].px]=dis[x]+1;
						que[tl]=e[i].px;
						++tl;
					}
				}
			}
			if(dis[tx]==-1){
				return 0;
			}
			return 1;
		}

		inline int dfs(int x,int tx,int fl){
			if(x==tx){
				return fl;
			}
			int rt=0;
			for(int i=st2[x];i!=-1;i=e[i].nxt){
				st2[x]=i;
				if(dis[x]+1==dis[e[i].px] && e[i].w!=0){
					int r=dfs(e[i].px,tx,min(fl-rt,e[i].w));
					e[i].w-=r;
					e[i^1].w+=r;
					rt+=r;
					if(rt==fl){
						break;
					}
				}
			}
			return rt;
		}

		inline int dinic(int nx,int sx,int tx){
			int rt=0;
			while(rt<inf0 && bfs(nx,sx,tx)){
				for(int i=1;i<=nx;++i){
					st2[i]=st[i];
				}
				rt+=dfs(sx,tx,inf0);
			}
			return rt;
		}

		int fg[N3+5];

		inline void efs(int x){
			if(fg[x]==1){
				return;
			}
			fg[x]=1;
			for(int i=st[x];i!=-1;i=e[i].nxt){
				if(e[i].w!=0){
					efs(e[i].px);
				}
			}
			return;
		}

		inline void get_ce(){
			for(int i=1;i<=n;++i){
				fg[i]=0;
			}
			efs(s);
			return;
		}
	}fl1,fl2;
	
	int u[M3+5],v[M3+5],w[M3+5];

	struct graph{
		int se[M3+5],ce[M3+5];
		int mi,mi2;
		int cs;
	}gp[K3*3+5];
	int len_gp;

	inline void get_mi(graph& gx){
		fl1.init();
		gx.mi=0;
		for(int i=1;i<=m;++i){
			if(gx.se[i]==-1){
				fl1.ade(u[i],v[i],inf0);
			}
			if(gx.se[i]==0){
				fl1.ade(u[i],v[i],w[i]);
			}
			if(gx.se[i]==1){
				gx.mi+=w[i];
			}
		}
		gx.mi+=fl1.dinic(n,s,t);
		return;
	}

	inline void go_work(graph& gx){
		get_mi(gx);
		gx.mi2=inf0;
		gx.cs=0;
		if(gx.mi>=inf0){
			return;
		}
		fl1.get_ce();
		int ctt=0;
		for(int i=1;i<=m;++i){
			gx.ce[i]=0;
			if(gx.se[i]<=0){
				if(fl1.fg[u[i]]==1 && fl1.fg[v[i]]==0){
					gx.ce[i]=1;
				}
			}
		}
		for(int i=1;i<=m;++i){
			if(gx.se[i]!=0){
				continue;
			}
			int val=0;
			if(gx.ce[i]==0){
				val=gx.mi+w[i];
			}
			else{
				fl2.len=fl1.len;
				for(int j=1;j<=n;++j){
					fl2.st[j]=fl1.st[j];
				}
				for(int j=0;j<=fl1.len;++j){
					fl2.e[j]=fl1.e[j];
				}
				fl2.ade(u[i],v[i],inf0);
				val=gx.mi+fl2.dinic(n,s,t);
			}
			if(val<gx.mi2){
				gx.mi2=val;
				gx.cs=i;
			}
		}
		return;
	}

	struct point_dui{
		int id;
		int num;
	}dui[K3*3+5];
	int len_dui;

	bool cmp(int d1,int d2){
		return dui[d1].num<dui[d2].num;
	}

	void push_dui(point_dui pd){
		++len_dui;
		dui[len_dui]=pd;
		int z=len_dui;
		while(1){
			if(z>1 && cmp(z,z>>1)){
				swap(dui[z],dui[z>>1]);
				z>>=1;
			}
			else{
				break;
			}
		}
		return;
	}

	void pop_dui(){
		swap(dui[1],dui[len_dui]);
		--len_dui;
		int z=1;
		while((z<<1)<=len_dui){
			int nxt=(z<<1);
			if(nxt!=len_dui && cmp(nxt|1,nxt)){
				nxt|=1;
			}
			if(cmp(nxt,z)){
				swap(dui[z],dui[nxt]);
				z=nxt;
			}
			else{
				break;
			}
		}
		return;
	}

	void solve(){
		inf0=1;
		int i0=1;
		for(int i=1;i<=m;++i){
			u[i]=u0[i0];
			v[i]=v0[i0];
			w[i]=w0[i0];
			++i0;
			if(u[i]==s && v[i]==t){
				sw+=w[i];
				--i;
				--m;
				continue;
			}
			inf0+=w[i];
		}
		++len_gp;
		go_work(gp[len_gp]);
		push_dui({len_gp,gp[len_gp].mi2});
		cout<<sw+gp[len_gp].mi<<'\n';
		for(int i=2;i<=k;++i){
			if(len_dui==0 || dui[1].num>=inf0){
				cout<<"-1\n";
				break;
			}
			int id=dui[1].id;
			cout<<sw+dui[1].num<<'\n';
			pop_dui();
			++len_gp;
			gp[len_gp]=gp[id];
			gp[len_gp].se[gp[id].cs]=1;
			go_work(gp[len_gp]);
			push_dui({len_gp,gp[len_gp].mi2});
			++len_gp;
			gp[len_gp]=gp[id];
			gp[len_gp].se[gp[id].cs]=-1;
			go_work(gp[len_gp]);
			push_dui({len_gp,gp[len_gp].mi2});
		}
		return;
	}
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>m>>s>>t>>k;
	for(int i=1;i<=m;++i){
		cin>>u0[i]>>v0[i]>>w0[i];
	}
	if(n<=N2 && m<=M2 && k<=K2 && m==n*2-4 && tt2::solve()==1){
		return 0;
	}
	if(n<=N1 && m<=M1 && k<=K1){
		tt1::solve();
		return 0;
	}
	if(n<=N3 && m<=M3 && k<=K3){
		tt3::solve();
		return 0;
	}
	return 0;
}
