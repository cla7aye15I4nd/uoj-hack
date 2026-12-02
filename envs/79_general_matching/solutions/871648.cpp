#include<cstdio>
#include<algorithm>
#define N 505
#define M 250005
using namespace std;

int n,m,ans,match[N],col[N],pre[N];
int tot,head[N],nxt[M],ver[M];
void insert(int x,int y) {
	ver[++tot]=y,nxt[tot]=head[x],head[x]=tot;
}
struct DSU {
	int fa[N];
	void clear(int n) {
		for(int i=1;i<=n;i++) fa[i]=i;
	}
	int find(int x) {return fa[x]!=x?fa[x]=find(fa[x]):x;}
	bool unite(int x,int y) {
		if((x=find(x))==(y=find(y))) return 0;
		return fa[y]=x,1;
	}
} t1;
int cnt,vis[N];
int lt,rt,q[N];
void aug(int S,int T) {
	int x=T;
	while(x) {
		int y=pre[x],z=match[y];
		match[x]=y,match[y]=x,x=z;
	}
}
int lca(int x,int y) {
	cnt++,x=t1.find(x),y=t1.find(y);
	while(vis[x]!=cnt) {
		vis[x]=cnt;
		x=t1.find(pre[match[x]]);
		if(y) swap(x,y);
	}
	return x;
}
void shrink(int x,int y,int r) {
	while(t1.find(x)!=r) {
		pre[x]=y,y=match[x];
		if(col[y]==2) col[y]=1,q[++rt]=y;
		t1.fa[x]=t1.fa[y]=r;
		x=pre[y];
	}
}
bool blossom(int S) {
	cnt=0,t1.clear(n);
	for(int i=1;i<=n;i++) vis[i]=col[i]=0;
	lt=1,rt=0,q[++rt]=S,col[S]=1;
	while(lt<=rt) {
		int x=q[lt++];
		for(int i=head[x],y;i;i=nxt[i]) {
			if(!col[y=ver[i]]) {
				col[y]=2,pre[y]=x;
				if(!match[y]) return aug(S,y),1;
				col[match[y]]=1,q[++rt]=match[y];
			}
			else if(col[y]==1&&t1.find(x)!=t1.find(y)) {
				int r=lca(x,y);
				shrink(x,y,r),shrink(y,x,r);
			}
		}
	}
	return 0;
}
int main() {
	scanf("%d%d",&n,&m);
	for(int i=1,x,y;i<=m;i++) scanf("%d%d",&x,&y),insert(x,y),insert(y,x);
	for(int i=1;i<=n;i++) if(!match[i]) ans+=blossom(i);
	printf("%d\n",ans);
	for(int i=1;i<=n;i++) printf("%d%c",match[i]," \n"[i==n]);
	return 0;
}
