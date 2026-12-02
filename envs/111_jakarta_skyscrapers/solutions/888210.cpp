#include <bits/stdc++.h>
using namespace std;
const int N = 30005;
int n,m,b[N],p[N],dis[N];
vector<int> g[N];
bitset<N> vis[N];
struct state
{
	int p,b;
	int d;
}s;
deque<state> q;
int main()
{
	scanf("%d%d",&n,&m);
	for (int i=0;i<m;i++)
	{
		scanf("%d%d",&b[i],&p[i]);
		if (i) g[b[i]].push_back(p[i]);
	}
	memset(dis,-1,sizeof(dis));
	s.p = p[0], s.b = b[0], s.d = 0;
	q.push_back(s);
	while (!q.empty())
	{
		s = q.front(); 
		int u = s.b, v = s.p, d = s.d;
		q.pop_front();
		if (vis[u][v]) continue;
		vis[u][v] = 1;
		if (dis[u] == -1 || dis[u] > d)
    {
			dis[u] = d;
  		for (int i=0;i<(int)g[u].size();i++)
  		{
  			s.p = g[u][i], s.d = dis[u];
  			q.push_front(s);
  		}
    }
		if (u + v < n) 
		{
			s.b = u+v, s.p = v, s.d = d+1;
			q.push_back(s);
		}
		if (u - v >= 0) 
		{
			s.b = u-v, s.p = v, s.d = d+1;
			q.push_back(s);
		}
	}
	printf("%d",dis[b[1]]);
	return 0;
}
