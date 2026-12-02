#include<bits/stdc++.h>
#define ll long long
#define fo(i,x,y) for(int i=(x);i<=(y);++i)
#define fu(i,x,y) for(int i=(x);i<(y);++i)
#define fd(i,x,y) for(int i=(x);i>=(y);--i)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=3e5+5,M=1.1e6+5;
int n,m,st,ed,k,t,bz[N];
struct nd{
	ll s;int i,o;
	bool operator<(nd x)const{return s>x.s;}
};
ll a[M];vi G[N];pii b[N];
priority_queue<nd>Q;
struct edge{int x,y,z;}e[N];
void dfs2(int x){
	bz[x]=1;
	for(int y:G[x])if(!bz[y])dfs2(y);
}
void dfs(int x,ll s){
	if(x>m){
		fo(i,1,n)bz[i]=0;
		dfs2(st);
		if(!bz[ed])a[++t]=s;
		return;
	}
	dfs(x+1,s+e[x].z);
	G[e[x].x].pb(e[x].y);
	dfs(x+1,s);
	G[e[x].x].pop_back();
}
const ll inf=1e18;
const int K=3055;
struct flow{
	int tt=1,cnt,q[K],S,T;
	int hd[K],nt[K],to[K],cur[K];ll v[K],dis[K];
	void add(int x,int y,int z){
		to[++tt]=y;nt[tt]=hd[x];hd[x]=tt;
		v[tt]=z;
	}
	void link(int x,int y,int z){
		add(x,y,z);add(y,x,0);
	}
	int bfs(int S,int T){
		fo(i,1,n){
			dis[i]=inf;
			cur[i]=hd[i];
		}
		dis[S]=0;
		int h=0,t=1;q[1]=S;
		while(h<t){
			int x=q[++h];
			for(int i=hd[x];i;i=nt[i]){
				int y=to[i];
				if(dis[y]==inf&&v[i]){
					dis[y]=dis[x]+1;
					q[++t]=y;
				}
			}
		}
		return dis[T]!=inf;
	}
	ll dfs(int x,int T,ll fw){
		if(x==T||!fw)return fw;
		ll nd=0;
		for(int i=cur[x];i&&fw;i=nt[i]){
			int y=to[i];cur[x]=i;
			if(dis[y]==dis[x]+1&&v[i]){
				ll Fw=dfs(y,T,min(fw,v[i]));
				if(!Fw)dis[y]=inf;
				else{ 
					fw-=Fw;nd+=Fw;
					v[i]-=Fw;v[i^1]+=Fw;
				}
			}
		}
		return nd;
	}
	ll dinic(int S,int T){
		ll ans=0;
		while(bfs(S,T)){
			ans+=dfs(S,T,inf);
			if(ans>=inf)return inf;
		}
		return ans;
	}
}eg,eg2;
int vis1[K],vis2[K];
struct node{
	int e1[K],e2[K],id;ll s;
	bool operator<(node x)const{return s>x.s;}
	bool work(){
		s=0;
		fo(i,1,m){
			eg.v[i<<1|1]=0;
			if(e1[i])s+=e[i].z,eg.v[i<<1]=0;
			else eg.v[i<<1]=e2[i]?inf:e[i].z;
		}
		s+=eg.dinic(st,ed);
		eg2=eg;
		fo(i,1,n)vis1[i]=vis2[i]=0;
		ll mn=inf;
		fo(i,1,m)if(!e1[i]&&!e2[i]){
			int x=e[i].x,y=e[i].y,z=e[i].z;
			if(eg.dis[x]==inf||eg.dis[y]!=inf){
				if(z<mn)mn=z,id=i;
				continue;
			}
			if(!vis1[x]){
				eg2=eg;vis1[x]=1;
				ll res=eg2.dinic(st,x);
				if(res<mn)mn=res,id=i;
			}
			if(!vis2[y]){
				eg2=eg;vis2[y]=1;
				ll res=eg2.dinic(y,ed);
				if(res<mn)mn=res,id=i;
			}
		}
		s+=mn;
		return mn!=inf;
	}
};
priority_queue<node>pq;
void push(node x){if(x.work())pq.push(x);}
int main(){
	scanf("%d%d%d%d%d",&n,&m,&st,&ed,&k);
	fo(i,1,m){
		int x,y,z;scanf("%d%d%d",&x,&y,&z);
		e[i]=(edge){x,y,z};
	}
	if(m<=20){
		dfs(1,0);
		sort(a+1,a+1+t);
		fo(i,1,min(t,k))printf("%lld\n",a[i]);
		if(t<k)puts("-1");
		return 0;
	}
	if(k<=100&&n<=50&&m<=1500){
		fo(i,1,m){
			eg.link(e[i].x,e[i].y,e[i].z);
		}
		printf("%lld\n",eg.dinic(st,ed));
		push((node){});
		fo(_,2,k){
			if(pq.empty())return puts("-1"),0;
			node x=pq.top();pq.pop();
			printf("%lld\n",x.s);
			int i=x.id;
			x.e1[i]=1;push(x);
			x.e1[i]=0;x.e2[i]=1;push(x);
		}
		return 0;
	}
	fo(i,1,m){
		if(e[i].x==st||e[i].x==ed)swap(e[i].x,e[i].y);
		G[e[i].x].pb(e[i].z);
	}
	ll s=0;
	fo(i,1,n)if(i!=st&&i!=ed){
		if(G[i][0]>G[i][1])swap(G[i][0],G[i][1]);
		s+=G[i][0];b[++t]=(pii){G[i][1]-G[i][0],G[i][1]};
	}
	sort(b+1,b+1+t);
	printf("%lld\n",s);
	Q.push((nd){s+b[1].fi,1,1});
	fo(_,2,k){
		if(Q.empty())return puts("-1"),0;
		nd x=Q.top();Q.pop();int i=x.i;
		printf("%lld\n",x.s);
		if(x.o==1){
			x.s-=b[i].fi;
			if(x.i<t){
				Q.push((nd){x.s+b[i+1].fi,i+1,1});
				Q.push((nd){x.s+b[i].fi+b[i+1].fi,i+1,1});
			}
			Q.push((nd){x.s+b[i].se,i,2});
		}
		else{
			if(i<t)Q.push((nd){x.s+b[i+1].fi,i+1,1});
		}
	}
}
