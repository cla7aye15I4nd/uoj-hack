#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
int n,m;
struct Node{
	int u,p,w;
};//idx jump dis
vector<int> a[N];
int b[N],c[N];
queue<Node> q;
bitset<N> vis[N];
bool visp[N];
int bfs(){
	for(int i=0;i<a[b[1]].size();i++){
		if(a[b[1]][i]==2) return 0;
		q.push((Node){b[1],c[a[b[1]][i]],0});
		vis[b[1]][c[a[b[1]][i]]]=1;
	}
	visp[b[1]]=1;
	while(!q.empty()){
		int u=q.front().u,p=q.front().p,w=q.front().w;
		q.pop();
		int v=u+p;
		if(v>=1&&v<=n){
			if(!visp[v]){
				for(int i=0;i<a[v].size();i++){
					if(a[v][i]==2) return w+1;
					if(!vis[v][c[a[v][i]]]){
						q.push((Node){v,c[a[v][i]],w+1});
						vis[v][c[a[v][i]]]=1;
					} 
				}
				visp[v]=1;
			}
			if(!vis[v][p]){
				q.push((Node){v,p,w+1});
				vis[v][p]=1;
			}
		}
		v=u-p;
		if(v>=1&&v<=n){
			if(!visp[v]){
				for(int i=0;i<a[v].size();i++){
					if(a[v][i]==2) return w+1;
					if(!vis[v][c[a[v][i]]]){
						q.push((Node){v,c[a[v][i]],w+1});
						vis[v][c[a[v][i]]]=1;
					} 
				}
				visp[v]=1;
			}
			if(!vis[v][p]){
				q.push((Node){v,p,w+1});
				vis[v][p]=1;
			}
		}
	}
	return -1;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>b[i]>>c[i];
		b[i]++;
		a[b[i]].push_back(i);
	}
	cout<<bfs();
	return 0;
}
