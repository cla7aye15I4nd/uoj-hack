#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const int N=1e6+7;
int n,tot=1,head[N];
struct{int v,ne;}e[N<<1];
void adde(int u,int v){
	e[++tot]={v,head[u]},head[u]=tot;
}
ull hc(ull x){
	x^=x<<11;
	x^=x>>4;
	x^=x<<5;
	x^=x>>13;
	return x;
}
ull a[N];
void dfs(int u,int f){
	a[u]=1;
	for(int i=head[u];i;i=e[i].ne){
		int v=e[i].v;
		if(v==f)continue;
		dfs(v,u);
		a[u]+=hc(a[v]);
	}
}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n;
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,adde(u,v),adde(v,u);
	dfs(1,0);
	sort(a+1,a+1+n);
	int ans=unique(a+1,a+1+n)-(a+1);
	cout<<ans;
	return 0;
}
