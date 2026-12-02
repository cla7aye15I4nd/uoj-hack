#include<bits/stdc++.h>
using namespace std;
struct requests{
	long long i,j;
	char hi,hj;
}a[1000010];
long long n,m,d,n2,f = 0;
char ans[1000010];
long long dfn[1000010],low[1000010],ins[1000010],bel[1000010],idx = 0,cnt = 0;
long long id[500010][3],st[1000010],top = 0;
char s[500010];
vector<long long> edges[1000010];
inline void dfs(long long x){
	dfn[x] = low[x] = ++idx;
	ins[x] = 1,st[++top] = x;
	for(auto y : edges[x]){
		if(!dfn[y]) dfs(y);
		if(ins[y]) low[x] = min(low[x],low[y]);
	}
	if(dfn[x]==low[x]){
		cnt++;
		while(1){
			long long y = st[top];top--;
			ins[y] = 0,bel[y] = cnt;
			if(y==x) break;
		}
	}
}
int main(){
	mt19937 rd(time(0));
	scanf("%lld %lld",&n,&d);
	scanf("%s",s+1);
	scanf("%lld",&m);
	for(int i = 1;i<=m;i++){
		scanf("%lld",&a[i].i),cin>>a[i].hi;
		scanf("%lld",&a[i].j),cin>>a[i].hj;
	}
	for(int o = 0;o<=100;o++){
		for(int j = 1;j<=n2;j++) dfn[j] = low[j] = ins[j] = bel[j] = 0;
		for(int j = 1;j<=n;j++) id[j][0] = id[j][1] = id[j][2] = 0;
		for(int j = 1;j<=n2;j++) edges[j].clear();
		n2 = idx = cnt = top = 0;
		for(int j = 1;j<=n;j++){
			if(s[j]=='x'){
				long long op = rd()%3;
				for(int k = 0;k<=2;k++) if(k!=op){
					id[j][k] = ++n2;
				}
			}
			else{
				for(int k = 0;k<=2;k++)if(k+'a'!=s[j]){
					id[j][k] = ++n2;
				}
			}
		}
		bool ok = 1;
		for(int j = 1;j<=m;j++){
			if(!id[a[j].i][a[j].hi-'A']||!id[a[j].j][a[j].hj-'A']){	
				if(id[a[j].i][a[j].hi-'A']&&!id[a[j].j][a[j].hj-'A']){
					long long u = 0;
					for(int k = 0;k<=2;k++) if(id[a[j].i][k]&&k!=a[j].hi-'A'){
						u = id[a[j].i][k];
					}
					if(u!=0) edges[id[a[j].i][a[j].hi-'A']].push_back(u);
					else ok = 0;
				}
				continue;
			}
			long long u = id[a[j].i][a[j].hi-'A'],v = id[a[j].j][a[j].hj-'A'];
			long long u2 = 0,v2 = 0;
			for(int k = 0;k<=2;k++)if(k!=a[j].hi-'A'&&id[a[j].i][k]){
				u2 = id[a[j].i][k];
			}
			for(int k = 0;k<=2;k++)if(k!=a[j].hj-'A'&&id[a[j].j][k]){
				v2 = id[a[j].j][k];
			}
			edges[u].push_back(v);
			if(u2&&v2) edges[v2].push_back(u2);
			else{
				if(v2&&!u2){
					edges[v2].push_back(v);
				}
			}
		}
		for(int i = 1;i<=n2;i++) if(!dfn[i]){
			dfs(i);
		}
		for(int i = 1;i<=n;i++){
			long long sum = 0;
			for(int k = 0;k<=2;k++) if(id[i][k]){
				sum++;
			}
			if(sum==1) continue;
			else{
				long long u = 0,v = 0;
				if(!id[i][0]) u = id[i][1],v = id[i][2];
				if(!id[i][1]) u = id[i][0],v = id[i][2];
				if(!id[i][2]) u = id[i][0],v = id[i][1];
				if(bel[u]==bel[v]) ok = 0;
			}
		}
		if(!ok) continue;
		for(int i = 1;i<=n;i++){
			long long sum = 0;
			for(int k = 0;k<=2;k++) if(id[i][k]){
				sum++;
			}
			if(sum==1){
				if(id[i][0]) ans[i] = 'A';
				if(id[i][1]) ans[i] = 'B';
				if(id[i][2]) ans[i] = 'C';
			}
			else{
				long long u = 0,v = 0,id1 = 0,id2 = 0;
				if(!id[i][0]) u = id[i][1],v = id[i][2],id1 = 1,id2 = 2;
				if(!id[i][1]) u = id[i][0],v = id[i][2],id1 = 0,id2 = 2;
				if(!id[i][2]) u = id[i][0],v = id[i][1],id1 = 0,id2 = 1;
				if(bel[u]<bel[v]) ans[i] = id1+'A';
				else ans[i] = id2+'A';
			}			
		}
		f = 1;
		break;
	}
	if(f){
		for(int i = 1;i<=n;i++) cout<<ans[i];
	}
	else printf("-1\n");
	return 0;
}
