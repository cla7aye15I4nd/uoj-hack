#include <bits/stdc++.h>
using namespace std;
//typedef long long ll;
#define int long long
const int N=1e5+10;
int n;
struct node{
	int a,b,c;
}input[N];
int lisan[N<<1],ln,fa[N<<1];
void init(){
	for(int i=1;i<=n*2;i++){
		fa[i]=i;
	}
	ln=1;
}
int find(int x){
	return x==fa[x]?x:fa[x]=find(fa[x]);
}
void Union(int x,int y){
	int a=find(x),b=find(y);
	if(a!=b){
		fa[a]=b;
	}
}
void solve(){
	cin>>n;
	init();
	for(int i=1;i<=n;i++){
		int a,b,c;
		cin>>a>>b>>c;
		input[i]={a,b,c};
		lisan[i]=a;
		lisan[i+n]=b;
	}
	sort(lisan+1,lisan+1+2*n);
	map<int,int>mp;
	mp[lisan[1]]=1;
	for(int i=2;i<=2*n;i++){
		if(lisan[i]!=lisan[ln]){
			lisan[++ln]=lisan[i];
			mp[lisan[ln]]=ln;
		}
	}
	for(int i=1;i<=n;i++){
		auto [a,b,c]=input[i];
		a=mp[a],b=mp[b];
		if(c==1){
			Union(a,b);
		}
	}
	for(int i=1;i<=n;i++){
		auto [a,b,c]=input[i];
		a=mp[a],b=mp[b];
		if(c==0){
			if(find(a)==find(b)){
				cout<<"NO"<<'\n';
				return;
			}
		}
	}
	cout<<"YES"<<'\n';
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int _=1;
	cin>>_;
	while(_--){
		solve();
	}
	return 0;
}

