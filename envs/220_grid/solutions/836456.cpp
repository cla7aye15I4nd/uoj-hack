#include<stdio.h>
#include<unordered_map>
#include<algorithm>
using namespace std;

const int nn=100005;
const int n2=nn<<1;
const int n3=n2+nn;
const int n12=n3<<2;
const int n48=n12<<2;
const int s1[]={-1,-1,-1,0,0,1,1,1};
const int s2[]={-1,0,1,-1,1,-1,0,1};

struct Point{
	int x,y;
	int num;
};
inline bool cmp1(const Point,const Point);
inline bool cmp2(const Point,const Point);

inline void Make(const int,const int);
int frst[n12],nxt[n48],go[n48],tot;

inline long long minn(const long long,const long long);

long long n,m;
Point a[nn];int ax;

inline int First1();
inline void Clear1();
int sum1[n3],sum2[n3];

inline void First2();
int F[n3],fX;

inline void First3();
unordered_map<int,int> mp[n3];
Point b[n12+nn];int bx;

inline void First4();

inline void First5();
inline void dfs(int,int);
int ans5;
int dfn[n12],low[n12],dim;

inline void work();
inline void Clear();

//inline void readI(int *x)
//{
//	*x=0;
//	char ch=getchar();
//	while(ch<48) ch=getchar();
//	while(ch>=48)
//	{
//		*x=(*x<<1)+(*x<<3)+(ch^48);
//		ch=getchar();
//	}
//	return;
//}
//inline void readL(long long *x)
//{
//	*x=0;
//	char ch=getchar();
//	while(ch<48) ch=getchar();
//	while(ch>=48)
//	{
//		*x=(*x<<1)+(*x<<3)+(ch^48);
//		ch=getchar();
//	}
//	return;
//}

int main()
{
	int qt;
	scanf("%d",&qt);
	while(qt--) work();
	
	return 0;
}

inline void work()
{
	scanf("%lld%lld%d",&n,&m,&ax);
//	readL(&n);readL(&m);readI(&ax);
	for(int i=1;i<=ax;++i) scanf("%d%d",&a[i].x,&a[i].y);
//	for(int i=1;i<=ax;++i){readI(&a[i].x);readI(&a[i].y);}
	
	if(n==1||m==1||n*m<=ax+2||!ax)
	{
		printf("%d\n",First1());
		return Clear1();
	}
	
	First2();
	First3();
	First4();
	First5();
	
	printf("%d\n",ans5);
	
	return Clear();
}
inline void Clear()
{
	for(int i=1;i<=bx;++i)
	{
		if(b[i].num>0)
			dfn[b[i].num]=0,low[b[i].num]=0,frst[b[i].num]=0;
	}
	while(bx) b[bx--]={0,0,0};
	n=0,m=0,ans5=0,dim=0,tot=0;
	return;
}

inline int First1()
{
	if(n*m<=ax+1) return -1;
	if(n*m==ax+2)
	{
		for(int i=1;i<=ax;++i) sum1[a[i].x]++,sum2[a[i].y]++;
		
		int jie1=0,jie2=0;
		for(int i=1;i<=n;++i)
		{
			if(sum1[i]==m-2) jie1=1;
			if(i<n&&sum1[i]==m-1&&sum1[i+1]==m-1) jie1=2;
		}
		for(int i=1;i<=m;++i)
		{
			if(sum2[i]==n-2) jie2=1;
			if(i<m&&sum2[i]==n-1&&sum2[i+1]==n-1) jie2=2;
		}
		for(int i=1;i<=n;++i) sum1[i]=0;
		for(int i=1;i<=m;++i) sum2[i]=0;
		if(jie1+jie2==3) return -1;
		return 0;
	}
	
	if(m==1)
	{
		if(!ax) return 1;
		sort(a+1,a+1+ax,cmp1);
		int op=(a[1].x!=1)+(a[ax].x!=n);
		for(int i=1;i<ax;++i) if(a[i].x+1!=a[i+1].x) op++;
		if(op==1) return 1;
		return 0;
	}
	if(n==1)
	{
		if(!ax) return 1;
		sort(a+1,a+1+ax,cmp1);
		int op=(a[1].y!=1)+(a[ax].y!=m);
		for(int i=1;i<ax;++i) if(a[i].y+1!=a[i+1].y) op++;
		if(op==1) return 1;
		return 0;
	}
	
	if(!ax) return 2;
	
	puts("wrong");
}
inline void Clear1()
{
	for(int i=1;i<=ax;++i) a[i]={0,0,0};ax=0;
	n=0,m=0;
	return;
}

inline void First2()
{
	for(int i=1;i<=ax;++i)
	{
		if(1<=a[i].x-1) F[++fX]=a[i].x-1;
		if(a[i].x) F[++fX]=a[i].x;
		if(a[i].x+1<=n) F[++fX]=a[i].x+1;
	}
	for(int i=1;i<=2;++i)if(i<=n){F[++fX]=i;F[++fX]=n-i+1;}
	sort(F+1,F+1+fX);
	fX=unique(F+1,F+1+fX)-(F+1);
	n=fX;
	for(int i=1,left,right,middle;i<=ax;++i)
	{
		left=1,right=fX;
		while(left<=right)
		{
			middle=left+right>>1;
			if(F[middle]<a[i].x) left=middle+1;
			else if(a[i].x<F[middle]) right=middle-1;
			else
			{
				a[i].x=middle;
				break;
			}
		}
	}
	while(fX) F[fX--]=0;
	
	for(int i=1;i<=ax;++i)
	{
		if(1<=a[i].y-1) F[++fX]=a[i].y-1;
		if(a[i].y) F[++fX]=a[i].y;
		if(a[i].y+1<=m) F[++fX]=a[i].y+1;
	}
	for(int i=1;i<=2;++i)if(i<=m){F[++fX]=i;F[++fX]=m-i+1;}
	sort(F+1,F+1+fX);
	fX=unique(F+1,F+1+fX)-(F+1);
	m=fX;
	for(int i=1,left,right,middle;i<=ax;++i)
	{
		left=1,right=fX;
		while(left<=right)
		{
			middle=left+right>>1;
			if(F[middle]<a[i].y) left=middle+1;
			else if(a[i].y<F[middle]) right=middle-1;
			else
			{
				a[i].y=middle;
				break;
			}
		}
	}
	while(fX) F[fX--]=0;
	
	if(m<n)
	{
		for(int i=1;i<=ax;i++) a[i].x^=a[i].y^=a[i].x^=a[i].y;
		n^=m^=n^=m;
	}
	
	return;
}
inline void First3()
{
	for(int i=1;i<=ax;++i) mp[a[i].x][a[i].y]=-i;
	
	for(int i=1,x,y;i<=2;++i) for(int j=1;j<=2;j++)
	{
		if(i>n||j>m) continue;
		
		x=i,y=j;
		if(!mp[x][y]){mp[x][y]=++bx;b[bx]={x,y,bx};}
		x=n-i+1,y=j;
		if(!mp[x][y]){mp[x][y]=++bx;b[bx]={x,y,bx};}
		x=i,y=m-j+1;
		if(!mp[x][y]){mp[x][y]=++bx;b[bx]={x,y,bx};}
		x=n-i+1,y=m-j+1;
		if(!mp[x][y]){mp[x][y]=++bx;b[bx]={x,y,bx};}
	}
	for(int i=1;i<=ax;++i)
	{
		for(int qw=0,x,y;qw<8;++qw)
		{
			x=a[i].x+s1[qw],y=a[i].y+s2[qw];
			if(1<=x&&x<=n&&1<=y&&y<=m&&!mp[x][y])
			{
				mp[x][y]=++bx;b[bx]={x,y,bx};
			}
		}
		
		if(!mp[1][a[i].y]){mp[1][a[i].y]=++bx;b[bx]={1,a[i].y,bx};}
		if(!mp[n][a[i].y]){mp[n][a[i].y]=++bx;b[bx]={n,a[i].y,bx};}
		if(!mp[a[i].x][1]){mp[a[i].x][1]=++bx;b[bx]={a[i].x,1,bx};}
		if(!mp[a[i].x][m]){mp[a[i].x][m]=++bx;b[bx]={a[i].x,m,bx};}
	}
	
	for(int i=1;i<=n;++i) mp[i].clear();
	
	while(ax)
	{
		b[++bx]={a[ax].x,a[ax].y,-ax};
		a[ax--]={0,0,0};
	}
	
//	printf("b[]=");for(int i=1;i<=bx;++i)//
//		printf("{%d,%d,%d} ",b[i].x,b[i].y,b[i].num);puts("");//
	
	return;
}

inline void First4()
{
	sort(b+1,b+1+bx,cmp1);
	for(int i=1;i<=bx;++i)
	{
		if(sum2[b[i].y]>0&&b[i].num>0)
		{
			Make(sum2[b[i].y],b[i].num);
			Make(b[i].num,sum2[b[i].y]);
		}
		sum2[b[i].y]=b[i].num;
	}
	for(int i=1;i<=m;++i) sum2[i]=0;
	
	sort(b+1,b+1+bx,cmp2);
	for(int i=1;i<=bx;++i)
	{
		if(sum1[b[i].x]>0&&b[i].num>0)
		{
			Make(sum1[b[i].x],b[i].num);
			Make(b[i].num,sum1[b[i].x]);
		}
		sum1[b[i].x]=b[i].num;
	}
	for(int i=1;i<=n;++i) sum1[i]=0;
	
	return;
}
inline void First5()
{
	ans5=2;
	
	dfs(1,0);
	
	for(int i=1;i<=bx;++i) if(!dfn[b[i].num]&&b[i].num>0) ans5=0;
	
	return;
}
void dfs(const int u,const int father)
{
	dfn[u]=low[u]=++dim;
	int cnt=0;
	for(int i=frst[u],v;i;i=nxt[i])
	{
		v=go[i];
//		printf("dfs-f-OK1 u=%d v=%d\n",u,v);//

//		if(v==father) continue;
//		printf("dfs-f-OK2 u=%d v=%d\n",u,v);//
		
		if(!dfn[v])
		{
			cnt++;
			dfs(v,u);
			low[u]=minn(low[u],low[v]);
			
			if(u!=1&&low[v]==dfn[u]) ans5=1;
		}
		else low[u]=minn(low[u],dfn[v]);
	}
	
	if(u==1)
	{
		if(cnt>1) ans5=1;
	}
	
//	printf("dfs-end u=%d,father=%d dfn=%d,low=%d,cnt=%d\n",//
//		u,father,dfn[u],low[u],cnt);//
	
	return;
}

inline bool cmp1(const Point p1,const Point p2)
{
	if(p1.x!=p2.x) return p1.x<p2.x;
	return p1.y<p2.y;
}
inline bool cmp2(const Point p1,const Point p2)
{
	if(p1.y!=p2.y) return p1.y<p2.y;
	return p1.x<p2.x;
}

inline void Make(const int x,const int y)
{
//	printf("Make-OK0 x=%d,y=%d\n",x,y);//
	nxt[++tot]=frst[x];frst[x]=tot;go[tot]=y;
	return;
}

inline long long minn(const long long x,const long long y)
{
	return (x<y?x:y);
}

/*
1
4 5 2
3 3
4 2
ans:1
*/
