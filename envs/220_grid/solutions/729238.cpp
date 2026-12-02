#include<bits/stdc++.h>
#define pii std::pair<int,int>
#define mkp std::make_pair
#define fir first
#define sec second
typedef long long ll;
inline void rd(){}
template<typename T,typename ...U>
inline void rd(T &x,U &...args){
	int ch=getchar();
	T f=1;x=0;
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	x*=f;rd(args...);
}

const int N=3e6+5;
const int M=1145141,BAS=1e9;
struct HashTable {
	struct Node{int next,value;pii key;}data[N];
	int head[M],size;
	int f(pii key){return(1ll*key.fir*BAS%M+key.sec)%M;}
	int operator[](pii key){
    	for (int p=head[f(key)];p;p=data[p].next)
    		if(data[p].key==key)return data[p].value;
    	return 0;
	}
	int get(pii key){
		for (int p=head[f(key)];p;p=data[p].next)
    		if(data[p].key==key)return data[p].value;
    	return 0;
	}
	int add(pii key,int value) {
		if(get(key))return 0;
	    data[++size]=Node{head[f(key)],value,key};
	    head[f(key)]=size;
	    return value;
	}
	inline void clear(){
		std::memset(head,0,sizeof head);
		size=0;
	}
}mp;
int eps=2;
const int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};
int n,m,c,cnt;
pii p[N];
int fst[N],nxt[N<<2],v[N<<2],idx;
inline void Add(int a,int b){
//	printf("%d %d\n",a,b);
	v[idx]=b,nxt[idx]=fst[a];
	fst[a]=idx++;
}
std::vector<pii> nodes;
inline void Add(pii p){
	int x=p.fir,y=p.sec;
	for(int dx=-eps;dx<=eps;++dx){
		for(int dy=-eps;dy<=eps;++dy){
			if(!dx&&!dy)continue;
			int X=x+dx,Y=y+dy;
			if(X<1||X>n||Y<1||Y>m)continue;
			if(mp[mkp(X,Y)])continue;
			mp.add(mkp(X,Y),++cnt);
			nodes.push_back(mkp(X,Y));
		}
	}
}
int dfn[N],low[N],cl[N],col,flag,rt,vis[N],fg2,ch;
inline void Check(int x){
	for(int dx=-1;dx<=1;dx++){
		for(int dy=-1;dy<=1;dy++){
			if(!dx||!dy)continue;
			int X=nodes[x].fir+dx,Y=nodes[x].sec+dy;
			int tmp=mp[mkp(X,Y)];
			if(X<1||X>n||Y<1||Y>m||(tmp>0&&tmp<=c))flag=1;
		}
	}
}
void Tarjan(int x){
	cl[x]=col;int son=0;
	dfn[x]=low[x]=++ch;
	for(int i=fst[x];~i;i=nxt[i]){
		int y=v[i];
		if(y<=c)continue;
		if(!dfn[y]){
			Tarjan(y);++son;
			low[x]=std::min(low[x],low[y]);
			if(low[y]==dfn[x]&&x!=rt)Check(x);
		}else low[x]=std::min(low[x],dfn[y]);
	}
	if(x==rt&&son>1)Check(x);
}
void DFS(int x){
	vis[x]=1;
	for(int i=fst[x];~i;i=nxt[i]){
		int y=v[i];
		if(vis[y])continue;
		if(cl[y]&&cl[y]!=col)fg2=1;
		DFS(y);
	}
}
inline void CLEAR(){
	for(int i=1;i<=cnt;i++)fst[i]=-1,vis[i]=dfn[i]=cl[i]=0;
	idx=col=flag=ch=fg2=cnt=0;
	mp.clear();nodes.clear();
}
int sum=0;
inline void Solve(){
	rd(n,m,c);
//	fprintf(stderr,"%d %d %d\n",n,m,c);
	nodes.push_back(mkp(0,0));
	for(int i=1;i<=c;i++){
		rd(p[i].fir,p[i].sec);
		mp.add(p[i],++cnt);nodes.push_back(p[i]);
	}
	if(1ll*n*m-c<=1){
		puts("-1");
		CLEAR();
		return ;
	}
	if(1ll*n*m-c==2){
		std::vector<pii> vec;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				if(!mp[mkp(i,j)])
					vec.push_back(mkp(i,j));
			}
		}
		if(vec[0].fir==vec[1].fir&&std::abs(vec[0].sec-vec[1].sec)==1)puts("-1");
		else if(vec[0].sec==vec[1].sec&&std::abs(vec[0].fir-vec[1].fir)==1)puts("-1");
		else puts("0");
		CLEAR();
		return ;
	}
	if(c==0&&(n==1||m==1)){
		puts("1");
		CLEAR();
		return ;
	}
	if(n==1||m==1)eps=3;
	else eps=2;
	for(int i=1;i<=c;i++)Add(p[i]);
//	int st=clock();
//	printf("%d\n",cnt);
	for(int t=1;t<=cnt;t++){
		for(int i=0;i<4;i++){
			int X=nodes[t].fir+dx[i],Y=nodes[t].sec+dy[i];
			int ch=mp[mkp(X,Y)];
			if(ch)Add(t,ch);
		}
	}
//	sum+=clock()-st;
//	fprintf(stderr,"time = %d\n",sum);
	for(int i=c+1;i<=cnt;i++){
		if(!dfn[i]){
			++col;rt=i;
			Tarjan(i);
		}
	}
	for(int i=c+1;i<=cnt;i++){
		if(!vis[i]){
			col=cl[i];
			DFS(i);
		}
	}
	if(fg2)puts("0");
	else if(flag)puts("1");
	else puts("2");
	CLEAR();
}
signed main(){
//	freopen("P1173_1.in","r",stdin);
//	freopen("1.out","w",stdout);
	int T;rd(T);
	memset(fst,-1,sizeof fst);
	while(T--)Solve();
	return 0;
}

