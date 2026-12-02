/* https://www.luogu.com.cn/problem/P6113 */

#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

using namespace std;

const int N=1005;

int n,m;
vector<int>nxt[N];
int Ans;

int match[N];
int fa[N];
int father(int x){return fa[x]==x?x:fa[x]=father(fa[x]);}
queue<int>stk;
int col[N] /* color of each node */,pre[N] /* pre node in the way */;

int cnt,bz[N];
int LCA(int x,int y){
	cnt++;
	x=father(x);y=father(y);
	while(bz[x]!=cnt){
		bz[x]=cnt;
		x=father(pre[match[x]]);
		if(y)swap(x,y);
	}
	return x;
}

void Blossom(int x,int y,int lca){
	while(father(x)!=lca){
		pre[x]=y;y=match[x];
		if(col[y]==2)col[y]=1,stk.push(y);
		if(father(x)==x)fa[x]=lca;
		if(father(y)==y)fa[y]=lca;
		x=pre[y];
	}
	return;
}

bool aug(int start){

	fr(i,1,n){
		fa[i]=i;
		col[i]=0;
		pre[i]=0;
	}
	while(!stk.empty())stk.pop();

	col[start]=1;
	stk.push(start);
	while(!stk.empty()){
		int x=stk.front();
		stk.pop();
		for(int y:nxt[x]){
			if(father(x)==father(y))continue;
			if(!col[y]){
				col[y]=2;pre[y]=x;
				if(!match[y]){ /* final find the way */
					for(int nw=y,lst,tmp;nw;nw=lst){
						tmp=pre[nw]; /* change the match */
						lst=match[tmp]; /* (lst,tmp) -> (tmp,nw) */
						match[nw]=tmp;
						match[tmp]=nw;
					}
					return 1;
				}
				col[match[y]]=1;stk.push(match[y]);
			}
			else if(col[y]==1){ /* the odd circle */
				int lca=LCA(x,y);
				Blossom(x,y,lca);
				Blossom(y,x,lca);
			}
		}
	}

	return 0;
}

int main(){

	ios::sync_with_stdio(false),cin.tie(nullptr);

	cin>>n>>m;
	fr(i,1,m){
		int x,y;
		cin>>x>>y;
		nxt[x].push_back(y);
		nxt[y].push_back(x);
	}

	fr(i,1,n)if(!match[i])Ans+=aug(i);
	cout<<Ans<<"\n";
	fr(i,1,n)cout<<match[i]<<" ";
	cout<<"\n";

	return 0;
}
