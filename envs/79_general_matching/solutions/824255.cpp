#include<bits/stdc++.h>
using namespace std;
const int N=1005;
int n,m,fl[N],fa[N],vst[N],pre[N],ma[N];
vector<int>V[N];
queue<int>q;
int LCA(int x,int y) {
	static int tim=0;
	tim++;
	x=fa[x],y=fa[y];
	while(vst[x]!=tim) {
		if(x) {
			vst[x]=tim;
			x=fa[pre[ma[x]]];
		}
		swap(x,y);
	}
	return x;
}
void blo(int x,int y,int lca) {
	while(fa[x]!=lca) {
		pre[x]=y;
		y=ma[x];
		if(fl[y]==1) {
			fl[y]=0;
			q.push(y);
		}
		fa[x]=fa[y]=fa[lca];
		x=pre[y];
	}
}
bool bfs(int S){
	for(int i=1;i<=n;i++) fa[i]=i;
	memset(fl,-1,sizeof(fl));
	while(!q.empty()) q.pop();
	fl[S]=0,q.push(S);
	while(!q.empty()) {
		int u=q.front(); q.pop();
		for(int v:V[u]) {
			if(fl[v]==-1) {
				pre[v]=u;
				fl[v]=1;
				if(!ma[v]) {
					for(int y=v,x=u;y&&x;x=pre[y]) {
						ma[y]=x;
						swap(ma[x],y);
					}
					return 1;
				}
				fl[ma[v]]=0;
				q.push(ma[v]);
			} else if(fl[v]==0&&fa[v]!=fa[u]){
				int lca=LCA(u,v);
				blo(u,v,lca),blo(v,u,lca);
			}
		}
	}
	return 0;
}
int main() {
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++) {
		int u,v; scanf("%d%d",&u,&v);
		V[u].push_back(v),V[v].push_back(u);
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		if(!ma[i]) ans+=bfs(i);
	}
	printf("%d\n",ans);
	for(int i=1;i<=n;i++) {
		printf("%d ",ma[i]);
	}
	return 0;
}
