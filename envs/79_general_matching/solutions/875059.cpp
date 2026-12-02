#include<bits/stdc++.h>
using namespace std;
const int MAXN=100005;
int n,m,tim,vis[MAXN],dfn[MAXN],match[MAXN],ff[MAXN],pre[MAXN],ans;
vector<int>vec[MAXN];
queue<int>q;
int Find(int x) {
	return x==ff[x]?x:ff[x]=Find(ff[x]);
}
int LCA(int u,int v) {
	++tim;
	while(dfn[u]!=tim) {
		dfn[u]=tim;
		u=Find(pre[match[u]]);
		if(v)swap(u,v);
	}
	return u;
}
void blossom(int u,int v,int w) {
	while(Find(u)!=w) {
		pre[u]=v,v=match[u];
		if(vis[v]==2) vis[v]=1,q.push(v);
		if(Find(u)==u) ff[u]=w;
		if(Find(v)==v) ff[v]=w;
		u=pre[v];
	}
}
bool Augment(int s) {
	for(int i=1; i<=n; ++i) vis[i]=pre[i]=0,ff[i]=i;
	while(!q.empty())q.pop();
	q.push(s),vis[s]=1;
	while(!q.empty()) {
		int u=q.front();
		q.pop();
		for(int v:vec[u]) {
			if(Find(u)==Find(v)||vis[v]==2) continue;
			if(vis[v]) {
				int w=LCA(u,v);
				blossom(u,v,w);
				blossom(v,u,w);
			} else {
				pre[v]=u,vis[v]=2;
				if(match[v]) vis[match[v]]=1,q.push(match[v]);
				else {
					for(int x=v,lst; x; x=lst)
						lst=match[pre[x]],match[match[x]=pre[x]]=x;
					return true;
				}
			}
		}
	}
	return false;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>n>>m;
	for(int i=1,u,v; i<=m; ++i) {
		cin>>u>>v;
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	for(int i=1; i<=n; ++i) 
		if(!match[i]&&Augment(i)) 
			++ans;
	cout<<ans<<endl;
	for(int i=1; i<=n; ++i) cout<<match[i]<<" \n"[i==n];
	tim=0;
	return 0;
}
