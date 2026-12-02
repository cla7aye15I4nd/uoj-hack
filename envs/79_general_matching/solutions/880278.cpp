#include<bits/stdc++.h>
using namespace std;
vector<int> e[1005];
queue<int> q;
int match[1005],cl[1005];
int pre[1005],f[1005];
int dfn[1005],qwq;
int n,m;
int find(int x)
{
	if(f[x]!=x) f[x]=find(f[x]);
	return f[x];
}
int lca(int x,int y)
{
	qwq++,x=find(x),y=find(y);
	while(dfn[x]!=qwq)
	{
		dfn[x]=qwq;
		x=find(pre[match[x]]);
		if(y) swap(x,y);
	}
	return x;
}
void blossom(int x,int y,int l)
{
	while(find(x)!=l)
	{
		pre[x]=y,y=match[x];
		if(find(x)==x) f[x]=l;
		if(find(y)==y) f[y]=l;
		if(cl[y]==2) cl[y]=1,q.push(y);
		x=pre[y];
	}
}
int bfs(int x)
{
	while(!q.empty()) q.pop();
	for(int i=1;i<=n;i++) cl[i]=pre[i]=0,f[i]=i;
	q.push(x),cl[x]=1;
	while(!q.empty())
	{
		int x=q.front();
		q.pop();
		for(int u:e[x])
		{
			if(cl[u]==2) continue;
			if(!cl[u])
			{
				pre[u]=x;
				if(!match[u])
				{
					int nw=u,v;
					while(pre[nw])
					{
						v=match[pre[nw]],match[nw]=pre[nw];
						match[pre[nw]]=nw,nw=v;
					}
					return 1;
				}
				cl[u]=2,cl[match[u]]=1;
				q.push(match[u]); 
			}
			else
			{
				int w=lca(u,x);
				blossom(x,u,w);
				blossom(u,x,w);
			}
		}
	}
	return 0;
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1,x,y;i<=m;i++)
	{
		scanf("%d%d",&x,&y);
		e[x].push_back(y);
		e[y].push_back(x);
	}
	int ans=0;
	for(int i=1;i<=n;i++)
	{
		if(!match[i]) ans+=bfs(i);
	}
	printf("%d\n",ans);
	for(int i=1;i<=n;i++) printf("%d ",match[i]);
}
