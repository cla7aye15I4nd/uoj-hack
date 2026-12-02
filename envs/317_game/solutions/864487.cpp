#include<bits/stdc++.h>
#define ll long long
using namespace std;
mt19937 rnd(time(0));
const int N=100005;
int n,d,m,id[10],op[N][2],x[N],y[N],head[N],nxt[N*2],to[N*2],E;
char s[N],b[N],h[N];
void add(int xx,int yy){
	to[++E]=yy;
	nxt[E]=head[xx];
	head[xx]=E;
}
int dfn[N],low[N],ins[N],c[N],tot,idx;
int stk[N],top;
void dfs(int u){
	dfn[u]=low[u]=++idx;
	ins[u]=1;
	stk[++top]=u;
	for(int i=head[u];i;i=nxt[i]){
		int v=to[i];
		if(!dfn[v]){
			dfs(v);
			low[u]=min(low[u],low[v]);
		}
		else{
			if(ins[v]){
				low[u]=min(low[u],dfn[v]);
			}
		}
	}
	if(dfn[u]==low[u]){
		tot++;
		while(1){
			int v=stk[top];
			c[v]=tot;
			ins[v]=0;
			top--;
			if(v==u){
				break;
			}
		}
	}
}
void tarjan(){
	memset(dfn,0,sizeof(int)*(2*n+1));
	memset(low,0,sizeof(int)*(2*n+1));
	tot=idx=0;
	for(int i=1;i<=n*2;i++){
		if(!dfn[i]){
			dfs(i);
		}
	}
}
int main(){
	scanf("%d%d%s",&n,&d,s+1);
	int now=0;
	for(int i=1;i<=n;i++){
		if(s[i]=='a'){
			op[i][0]=1;
			op[i][1]=2;
		}
		else if(s[i]=='b'){
			op[i][0]=0;
			op[i][1]=2;
		}
		else if(s[i]=='c'){
			op[i][0]=0;
			op[i][1]=1;
		}
		else{
			id[++now]=i;
		}
	}
	scanf("%d",&m);
	for(int i=1;i<=m;i++){
		scanf("%d %c %d %c",&x[i],&b[i],&y[i],&h[i]);
	}
	int step=150;
	while(step--){
		E=0;
		memset(head,0,sizeof(int)*(2*n+1));
		for(int i=1;i<=d;i++){
			int rd=rnd()%3;
			op[id[i]][0]=(rd+1)%3;
			op[id[i]][1]=(rd+2)%3;
		}
		for(int i=1;i<=m;i++){
			if(op[x[i]][0]==b[i]-'A'){
				if(op[y[i]][0]==h[i]-'A'){
					add(x[i],y[i]);
					add(n+y[i],n+x[i]);
				}
				else if(op[y[i]][1]==h[i]-'A'){
					add(x[i],n+y[i]);
					add(y[i],n+x[i]);
				}
				else{
					add(x[i],n+x[i]);
				}
			}
			else if(op[x[i]][1]==b[i]-'A'){
				if(op[y[i]][0]==h[i]-'A'){
					add(n+x[i],y[i]);
					add(n+y[i],x[i]);
				}
				else if(op[y[i]][1]==h[i]-'A'){
					add(n+x[i],n+y[i]);
					add(y[i],x[i]);
				}
				else{
					add(n+x[i],x[i]);
				}
			}
		}
		tarjan();
		int flag=0;
		for(int i=1;i<=n;i++){
			if(c[i]==c[n+i]){
				flag=1;
				break;
			}
		}
		if(flag){
			continue;
		}
		for(int i=1;i<=n;i++){
			if(c[i]<c[n+i]){
				printf("%c",'A'+op[i][0]);
			}
			else{
				printf("%c",'A'+op[i][1]);
			}
		}
		return 0;
	}
	printf("-1\n");
	return 0;
}
