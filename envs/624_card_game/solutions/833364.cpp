#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace IO{
#pragma GCC optimize("Ofast,O3,inline,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
static unsigned int precision=6,POW[10]={1,10,100,1000,10000,100000,1000000,10000000,100000000,1000000000};static char obuf[100000],*p3=obuf;
#ifdef ONLINE_JUDGE
static char ibuf[100000],*p1=ibuf,*p2=ibuf;
#define getchar()((p1==p2)&&(p2=(p1=ibuf)+fread(ibuf,1,100000,stdin),p1==p2)?(EOF):(*p1++))
#endif
#define putchar(x)((p3==obuf+100000)&&(fwrite(obuf,p3-obuf,1,stdout),p3=obuf),*p3++=x)
inline int64_t read(){int64_t s=0;int w=1;char ch;while(ch=getchar(),!(ch>47&&ch<58)&&(ch!=EOF))if(ch=='-')w=-1;if(ch==EOF)return 0;while((ch>47&&ch<58))s=s*10+ch-48,ch=getchar();return s*w;}template<typename T>static inline bool read(T&s){s=0;int w=1;char ch;while(ch=getchar(),!(ch>47&&ch<58)&&(ch!=EOF))if(ch=='-')w=-1;if(ch==EOF)return 0;while((ch>47&&ch<58))s=s*10+ch-48,ch=getchar();return s*=w,1;}template<typename T>static inline void print(T x){if(x<0)putchar('-'),x=-x;if(x>9)print(x/10);putchar(x%10+48);}static inline bool read(char&s){while(s=getchar(),isspace(s)&&s!=EOF);return s!=EOF;}static inline void print(char x){putchar(x);}static inline bool read(char*s){char ch;while(ch=getchar(),(ch<33)&&ch!=EOF);if(ch==EOF)return 0;while(!(ch<33)&&(ch!=EOF))*s++=ch,ch=getchar();*s='\0';return 1;}static inline void print(char*x){while(*x)putchar(*x++);}static inline void print(const char*x){for(int i=0;x[i];i++)putchar(x[i]);}static inline bool read(std::string&s){s="";char ch;while(ch=getchar(),(ch<33)&&ch!=EOF);if(ch==EOF)return 0;while(!(ch<33))s+=ch,ch=getchar();return 1;}static inline void print(std::string x){for(int i=0,n=x.size();i<n;i++)putchar(x[i]);}static inline bool read(bool&b){char ch;while(ch=getchar(),(ch<33)&&ch!=EOF);return ch==EOF?0:(b=ch^48,1);}static inline void print(bool b){putchar(b+48);}static inline bool read(double&x){char ch=getchar();int f=1;for(;(ch<48||57<ch)&&(ch!=EOF);ch=getchar())if(ch=='-')f=-1;if(ch==EOF)return 0;for(x=0;47<ch&&ch<58;ch=getchar())x=x*10+(ch^48);if(ch!='.')return x*=f,1;double y=0.1;for(ch=getchar();47<ch&&ch<58;ch=getchar())x+=y*(ch^48),y/=10;return x*=f,1;}static inline void print(double x){if(x<0)putchar('-'),x=-x;if(!precision)print((unsigned long long)(x-(unsigned long long)(x)>=0.5?x+1:x));else{unsigned long long xx=x;double y=((x-xx)*POW[precision]);unsigned long long yy=(y-(unsigned long long)(y)>=0.5?y+1:y);if(yy==POW[precision])xx++,yy=0;print(xx),putchar('.');for(int j=precision-1;~j;j--)putchar(48+yy/POW[j]%10);}}template<typename T,typename...T1>static inline int read(T&a,T1&...other){return read(a)+read(other...);}template<typename T,typename...T1>static inline void print(T a,T1...other){print(a),print(other...);}static struct Fast_IO{bool flag=1;inline~Fast_IO(){fwrite(obuf,p3-obuf,1,stdout);}inline void SetPrecision(int x){if(x>9)throw runtime_error("Precision too high!");else if(x<0)throw runtime_error("Precision too low!");else precision=x;}inline operator bool(){return flag;}}io;Fast_IO&operator>>(Fast_IO&io,char*b){return io.flag&=read(b),io;}template<typename T>static Fast_IO&operator>>(Fast_IO&io,T&b){return io.flag&=read(b),io;}template<typename T>static Fast_IO&operator<<(Fast_IO&io,T b){return print(b),io;}
#define cout io
#define cin io
#define endl '\n'
}using namespace IO;
int n,m;
int a[2000005],b[2000005],l[2000005];
int pma[2000005],pmi[2000005];
int sma[2000005],smi[2000005];
int tmp[2000005],tpm[2000005];
vector<int>fl[2000005];
int gt(int x)
{
	int L=1,R=l[0],an=l[0]+1;
	while(L<=R)
	{
		int mid=(L+R)/2;
		if(l[mid]>x) an=mid,R=mid-1;
		else L=mid+1;
	}
	return an;
}
int ck(int x)
{
	int id=1;
	for(int i=1;i<=l[0];i++)
	{
		int L=l[i],R=L+x;
		while(l[id]<=R&&id<=l[0]) id++;
		if(pma[i-1]>R||pmi[i-1]<L) continue;
		if(sma[id]>R||smi[id]<L) continue;
		if(tmp[i-1]+tpm[id]>m) continue;
		return 1;
	}
	return 0;
}
signed main()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i],l[++l[0]]=a[i];
	for(int i=1;i<=n;i++) cin>>b[i],l[++l[0]]=b[i];
	sort(l+1,l+1+l[0]),l[0]=unique(l+1,l+1+l[0])-l-1;
	for(int i=1;i<=n;i++) a[i]=lower_bound(l+1,l+1+l[0],a[i])-l,b[i]=lower_bound(l+1,l+1+l[0],b[i])-l,fl[a[i]].push_back(i);
	pma[0]=-2e18,pmi[0]=2e18;
	for(int i=1;i<=l[0];i++)
	{
		pma[i]=pma[i-1],pmi[i]=pmi[i-1],tmp[i]=tmp[i-1];
		for(int x:fl[i]) pma[i]=max(pma[i],l[b[x]]),pmi[i]=min(pmi[i],l[b[x]]),tmp[i]++;
	}
	sma[l[0]+1]=-2e18,smi[l[0]+1]=2e18;
	for(int i=l[0];i>=1;i--)
	{
		sma[i]=sma[i+1],smi[i]=smi[i+1],tpm[i]=tpm[i+1];
		for(int x:fl[i]) sma[i]=max(sma[i],l[b[x]]),smi[i]=min(smi[i],l[b[x]]),tpm[i]++;
	}
	int l=0,r=1e9,an=0;
	while(l<=r)
	{
		int mid=(l+r)/2;
		if(ck(mid)) r=mid-1,an=mid;
		else l=mid+1;
	}
	cout<<an<<"\n";
	return 0;
}
