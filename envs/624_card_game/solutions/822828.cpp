#include<bits/stdc++.h>
#define int long long
using namespace std;
static char buf[1000002],*pa(buf),*pb(buf);
#define gc pa==pb&&(pb=(pa=buf)+fread(buf,1,1000000,stdin),pa==pb)?EOF:*pa++
constexpr char _char='-';
inline int read()
{
	int x=0;bool f=0;char c=gc;
	while(!isdigit(c))f^=(c==_char),c=gc;
	while(isdigit(c))x=(x<<3)+(x<<1)+(c^48),c=gc;
	return f?-x:x;
}
inline void towrite(int x)
{
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
inline void write(int x)
{
	if(x<0)
	{
		putchar(_char);
		if(x<-9)towrite(x/-10);
		putchar((-(x%10))^48);
		return;
	}
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
constexpr int N=1e6+10;
int n,m,l,r,ans=1e18,cnt[N],sum;
struct node{int a,id,b;}a[N<<1];
bool mycmp(node p,node q){return p.a<q.a;}
signed main()
{
	n=read(),m=read();
	for(int i=1;i<=n;i=-~i)a[i].a=read(),a[i].id=i,a[i].b=1;
	for(int i=1;i<=n;i=-~i)a[i+n].a=read(),a[i+n].id=i,a[i+n].b=0;
	n<<=1;
	sort(a+1,a+n+1,mycmp);
	for(r=n;r;r=~-r)
	{
		if(cnt[a[r].id]||(sum==m&&a[r].b))break;
		cnt[a[r].id]=-~cnt[a[r].id],sum+=a[r].b;
	}
	for(;l<=n;l=-~l)
	{
		if(a[r].a-a[l].a<ans)ans=a[r].a-a[l].a;
		cnt[a[l].id]=-~cnt[a[l].id],sum+=a[l].b;
		while(r<=n&&(cnt[a[l].id]>1||sum>m))r=-~r,cnt[a[r].id]=~-cnt[a[r].id],sum-=a[r].b;
		if(r>n)break;
	}
	write(ans);
	return 0;
}
