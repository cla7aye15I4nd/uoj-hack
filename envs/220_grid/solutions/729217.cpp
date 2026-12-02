#include<bits/stdc++.h>
#define fir first
#define sec second
using namespace std;
void rd(){}
template<typename T,typename... U> void rd(T &x,U&... arg){
	x=0;int f=1,c=getchar();
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9') x=x*10+c-48,c=getchar();
	x*=f;rd(arg...);
}
typedef pair<int,int> pii;
int dx[4]={-1,0,0,1},dy[4]={0,-1,1,0};
int Dx[8]={-1,-1,-1,0,0,1,1,1},Dy[8]={-1,0,1,-1,1,-1,0,1}; 
const int maxn=1e5+5,maxN=maxn*25,maxm=maxN*4;
struct edge{int v,prev;}E[maxm];
int N,M,C,n,head[maxN],cnt,col[maxN];
pii a[maxN];
struct Hash_Table{
	static const int P=1145141;
	struct node{
		pii key;int val;node *nxt;
		node(pii key={0,0},int val=0,node *nxt=0):key(key),val(val),nxt(nxt){}
	};
	node *hd[P];
	inline int H(pii p){return (int)((p.fir*1000000000ll+p.sec)%P);}
	void insert(pii key,int val){node *u=new node(key,val,hd[H(key)]);hd[H(key)]=u;}
	node *find(pii key){
		for(node *u=hd[H(key)];u;u=u->nxt)
			if(u->key==key)
				return u;
		return 0;
	}
	bool count(pii key){return find(key)!=0;}
	int at(pii key){return find(key)->val;}
	void clear(){
		for(int i=0;i<P;hd[i++]=0){
			node *u=hd[i],*v;
			while(u){
				v=u->nxt;
				delete u;
				u=v;
			}
		}
	}
}mp;
void add(int u,int v){E[++cnt]={v,head[u]};head[u]=cnt;}
void dfs_col(int u){
	col[u]=col[0];
	for(int i=head[u],v=E[i].v;i;v=E[i=E[i].prev].v)
		if(!col[v]&&v>C)
			dfs_col(v);
}
int dfn[maxN],low[maxN],rt;
bitset<maxN> is;
void tarjan(int u){
	dfn[u]=low[u]=++dfn[0];
	int son=0;
	for(int i=head[u],v=E[i].v;i;v=E[i=E[i].prev].v)
		if(v>C&&!dfn[v]){
			son++;
			tarjan(v);
			low[u]=min(low[u],low[v]);
			if(u!=rt&&low[v]>=dfn[u]) is[u]=1;
		}else if(v>C) low[u]=min(low[u],dfn[v]);
	if(u==rt&&son>1) is[u]=1;
}
void __main(){
	mp.clear();
	rd(N,M,C);
	n=C;
	for(int i=1,x,y;i<=C;i++) rd(x,y),mp.insert(a[i]={x,y},i);
	if(1LL*N*M-C<=1){puts("-1");return;}
	if(1LL*N*M-C==2)
		for(int i=1;i<=N;i++)
			for(int j=1;j<=M;j++)
				if(!mp.count({i,j})&&((i<N&&!mp.count({i+1,j}))||(j<M&&!mp.count({i,j+1})))){
					puts("-1");
					return;
				}
	int V=N==1||M==1?3:2; 
	for(int i=1;i<=C;i++)
		for(int x=max(1,a[i].fir-V);x<=min(N,a[i].fir+V);x++)
			for(int y=max(1,a[i].sec-V);y<=min(M,a[i].sec+V);y++)
				if(!mp.count({x,y}))
					mp.insert({x,y},++n),a[n]={x,y};
	is.reset();
	cnt=col[0]=dfn[0]=0;
	for(int i=1;i<=n;i++) head[i]=col[i]=dfn[i]=0;
	for(int i=1;i<=n;i++)
		for(int j=0;j<4;j++){
			int nx=a[i].fir+dx[j],ny=a[i].sec+dy[j];
			if(mp.count({nx,ny})) add(i,mp.at({nx,ny}));
		}
	for(int i=C+1;i<=n;i++)
		if(!col[i])
			col[0]++,dfs_col(i);
	bool flag=0;
	queue<int> q;
	for(int i=C+1;i<=n;i++) q.push(i);
	while(!q.empty()){
		int u=q.front();q.pop();
		for(int i=head[u],v=E[i].v;i;v=E[i=E[i].prev].v)
			if(!col[v]) col[v]=col[u],q.push(v);
			else flag|=col[v]!=col[u];
	}
	if(flag){puts("0");return;}
	for(int i=C+1;i<=n;i++)
		if(!dfn[i])
			tarjan(rt=i);
	flag=N==1||M==1;
	for(int i=C+1;i<=n&&!flag;i++)
		for(int j=0;j<8&&is[i];j++){
			int nx=a[i].fir+Dx[j],ny=a[i].sec+Dy[j];
			flag|=mp.count({nx,ny})&&mp.at({nx,ny})<=C;
		}
	puts(flag?"1":"2");
}
int main(){
	int T;rd(T);
	while(T--) __main();
	return 0;
}
