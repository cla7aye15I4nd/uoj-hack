#include<stdio.h>
#include<string.h>
#include<iostream>
#include<iomanip>
#include<algorithm>
typedef long double db;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int word;
typedef unsigned short hword;
typedef unsigned char byte;

const int length=11;
struct BigDouble{
	int n;
	char neg;
	hword num[length];
	inline BigDouble(){}
	inline BigDouble(const BigDouble &)=default;
	inline BigDouble(short x){
		if(x==0){
			neg=0;
			return;
		}else if(x>0) neg=1;
		else neg=-1,x=-x;
		memset(num,0,sizeof(num));
		word get=x;
		n=0,get<<=16;
		while((get>>16)>1) get>>=1,++n;
		num[0]=get>>16,num[1]=get;
	}
	inline bool absle(const BigDouble &p)const{
		if(neg==0) return 1;
		if(p.neg==0) return 0;
		if(n!=p.n) return n<p.n;
		for(word i=0;i<length;++i)
			if(num[i]<p.num[i]) return 1;
			else if(num[i]>p.num[i]) return 0;
		return 1;
	}
	inline bool operator<=(const BigDouble &p)const{
		if(neg!=p.neg) return neg<p.neg;
		if(neg==0) return 1;
		if(neg==1) return absle(p);
		return p.absle(*this);
	}
	inline void operator>>=(const word id){
		if(n+=id,neg==0) return;
		const word u=id/16,v=id%16;
		if(u){
			if(u>=length){
				memset(num,0,sizeof(num));
				return void(neg=0);
			}
			for(int i=length-1;i>=u;--i)
				num[i]=num[i-u];
			for(int i=0;i<u;++i) num[i]=0;
		}
		if(v){
			for(int i=length-1;i;--i)
				num[i]=(1u*num[i-1]<<16|num[i])>>v;
			num[0]>>=v;
		}
		bool check0=1;
		for(int i=0;i<length;++i)
			if(num[i]){
				check0=0;
				break;
			}
		if(check0) neg=0;
	}
	inline void match(){
		word get=0;
		while(get<length&&!num[get]) ++get;
		if(get==length) return void(neg=0);
		if(get){
			n-=16*get;
			for(int i=0;i+get<length;++i)
				num[i]=num[i+get];
			for(int i=length-get;i<length;++i) num[i]=0;
		}
		get=num[0];
		word id=0;
		while(get>1) get>>=1,++id;
		*this>>=id;
	}
	inline void plus(BigDouble &p){
		
		if(neg==0) return void(*this=p);
		if(p.neg==0) return;
		if(n>p.n) p>>=n-p.n;
		else if(n<p.n) *this>>=p.n-n;
		if(neg==0) return void(*this=p);
		if(p.neg==0) return;
		word get=neg!=p.neg;
		for(int i=length-1;i>=0;--i){//补码加法
			get+=1u*num[i]+hword(neg==p.neg? p.num[i]:~p.num[i]);
			num[i]=get,get>>=16;
		}
		if(num[0]>>15&1){//加出来是负的
			get=1,neg=-neg;
			for(int i=length-1;i>=0;--i){
				get+=hword(~num[i]);
				num[i]=get,get>>=16;
			}
		}
		match();
	}
	inline void operator+=(BigDouble p){plus(p);}
	inline void operator-=(BigDouble p){p.neg=-p.neg,plus(p);}
	inline BigDouble operator+(BigDouble p)const{
		BigDouble ans=*this;
		return ans.plus(p),ans;
	}
	inline BigDouble operator-(BigDouble p)const{
		BigDouble ans=*this;
		return p.neg=-p.neg,ans.plus(p),ans;
	}
	inline void operator*=(const BigDouble &p){
		if(n+=p.n,neg*=p.neg,neg==0)
			return void(memset(num,0,sizeof(num)));
		ull ans[length<<1];
		memset(ans,0,sizeof(ans));
		for(word i=0;i<length;++i)
			for(word j=0;j<length;++j)
				ans[i+j]+=1ull*num[i]*p.num[j];
		ull get=0;
		for(word i=length<<1;i--;){
			get+=ans[i];
			if(i<length) num[i]=get;
			get>>=16;
		}
		get=num[0];
		if(get==0) putchar('?');
		word id=0;
		while(get>1) get>>=1,++id;
		*this>>=id;
	}
	inline BigDouble operator*(BigDouble p)const{
		return p*=*this,p;}
	inline BigDouble(BigDouble p,const BigDouble &q){//除法（加减交替法）
		if(p.neg==0){
			neg=0;
			memset(num,0,sizeof(num));
			return;
		}
		if(q.neg==0) puts("/0"),exit(0);
		neg=p.neg*q.neg,n=p.n-q.n;
		for(int i=0,j=0;i<length;++i,j=15)
			for(num[i]=0;j>=0;--j){
				if(p.num[0]>>15&1){
					word get=0;
					for(int i=length-1;i>=0;--i){
						get+=1u*p.num[i]+q.num[i];
						p.num[i]=get,get>>=16;
					}
				}else{
					word get=1;
					for(int i=length-1;i>=0;--i){
						get+=1u*p.num[i]+hword(~q.num[i]);
						p.num[i]=get,get>>=16;
					}
				}
				num[i]|=((p.num[0]>>15&1)^1)<<j;
				for(word i=0;i<length;++i)
					if(p.num[i]<<=1,i+1<length)
						p.num[i]|=p.num[i+1]>>15&1;
			}
		match();
	}
	inline BigDouble operator/(const BigDouble &p)
		const{return BigDouble(*this,p);}
	inline void operator/=(const BigDouble &p){
		*this=BigDouble(*this,p);}
	long double operator()()const{
		if(n< -100||neg==0) return 0;
		long double ans=0,get=1;
		for(int i=0;i<length;++i){
			ans+=num[i]*get;
			get/=65536;
		}
		int now=n;
		while(now<0) ++now,ans/=2;
		while(now>0) --now,ans*=2;
		return ans*neg;
	}
}eps(1);
struct READ{
	char c,w;
	inline READ(){eps.n-=128,c=getchar();}
	template<typename type>
	inline READ& operator>>(type &num){
		for(w=1;'0'>c||c>'9';c=getchar())
			w=c=='-'? -1:1;
		for(num=0;'0'<=c&&c<='9';c=getchar())
			num=num*10+(c-'0');
		return num*=w,*this;
	}
	inline READ& operator>>(BigDouble &num){
		short x;
		return *this>>x,num=BigDouble(x),*this;
	}
}cin;
typedef BigDouble ld;
byte n,m,t;//非基变量（自由元）和基变量（非自由元）个数
const byte nsize=25,msize=25;
struct LP{//单纯形表
	ld a[msize][nsize+msize],b[msize],c[nsize],ans;
	//A'=[A|I],A'\vec{x}=\vec{b},maximize \vec{c}^T\vec{x}
	byte id[nsize+msize],pos[nsize+msize];//第 i 列的变量编号
	virtual ld pivot(byte u,byte v){
		//u 为入基变量（非基变量（自由元）->基变量（非自由元）），为列 1<=u<=n
		//v 为出基变量（基变量（非自由元）->非基变量（自由元）），为行 1<=v<=m
		std::swap(id[u],id[n+v]);
		pos[id[u]]=u,pos[id[n+v]]=n+v;
		const ld get=a[v][u];//此处可能存在误差
		a[v][u]=1;
		for(byte i=1;i<=m;++i) if(i!=v){
			a[i][u]/=get,a[i][u].neg=-a[i][u].neg;
			for(byte j=0;j<=n;++j) if(j!=u)
				a[i][j]+=a[i][u]*a[v][j];
			b[i]+=a[i][u]*b[v];
		}
		const ld cu=c[u];
		b[v]/=get,c[u]=0;
		for(byte j=0;j<=n;++j)
			a[v][j]/=get,c[j]-=cu*a[v][j];
		return ans+=cu*b[v],get;
	}
	inline bool simplex(){
		while(1){
			bool best=1;
			for(int u=0;u<=n;++u) if(eps<=c[u]){
				best=0;
				bool unbounded=1;
				for(int v=1;v<=m;++v) 
					if(eps<=a[v][u]) unbounded=0;
				if(unbounded) return 1;//无界（x_u 可以无限增大）
			}
			if(best) return 0;
			int nextu=-1,nextv=-1;
			for(int u=0;u<=n;++u) 
				if(eps<=c[u]){ //入基变量选取采用 Dantzig 规则
					int v_=-1;
					for(int v=1;v<=m;++v) if(eps<=a[v][u]){ //出基变量选取采用字典序法则
						if(v_==-1) v_=v;
						else if(b[v]/a[v][u]+eps<=b[v_]/a[v_][u]) v_=v;
						else if((b[v]/a[v][u]-b[v_]/a[v_][u]).absle(eps)) 
							for(int i=0;i<=n+m;++i){
								if(a[v][pos[i]]/a[v][u]+eps<=a[v_][pos[i]]/a[v_][u]) v_=v;
								else if((a[v][pos[i]]/a[v][u]-a[v_][pos[i]]/a[v_][u]).absle(eps)) continue;
								break;
							}
					}
					if(v_!=-1){
						if(nextu==-1) nextu=u,nextv=v_;
						else if(c[nextu]*a[v_][u]<=c[u]*a[nextv][nextu]) nextu=u,nextv=v_;
					}
				}
			pivot(nextu,nextv);
		}
	}
};
struct auxLP: public LP{
	ld c[nsize],ans;//使用辅助线性规划时对原始线性规划目标函数的备份
	ld pivot(byte u,byte v) override{
		const ld get=LP::pivot(u,v),cu=c[u];
		c[u]=0;
		for(byte j=0;j<=n;++j) c[j]-=cu*a[v][j];
		return ans+=cu*b[v],get;
	}
	inline void copy(){
		memcpy(LP::c,c,sizeof(c));
		LP::ans=ans;
	}
	inline void operator()(){
		[&](){
			for(int i=1;i<=m;++i) if(id[n+i]==n+m){
				for(int j=0;j<=n;++j) if(eps<=a[i][j])
					return void(pivot(j,i));
				puts("?");
				exit(0);
			}
		}();
		for(int i=1;i<=n;++i) if(id[i]==n+m){
			std::swap(id[0],id[i]);
			pos[id[0]]=0,pos[id[i]]=i;
			std::swap(c[0],c[i]);
			for(int j=1;j<=m;++j) std::swap(a[j][0],a[j][i]);
			break;
		}
		for(int i=1;i<m;++i) if(id[n+i]==0){
			std::swap(id[n+i],id[n+m]);
			pos[id[n+i]]=n+i,pos[id[n+m]]=n+m;
			std::swap(b[i],b[m]);
			for(int j=0;j<=n;++j) std::swap(a[i][j],a[m][j]);
			break;
		}
		c[0]=0;
		for(int i=1;i<=m;++i) a[i][0]=0;
		--m;
		copy();
	}
}lp;
int main(){
	cin>>n>>m>>t;
	for(byte i=1;i<=n;++i) cin>>lp.c[i];
	byte min=1;
	for(byte i=1;i<=m;++i){
		for(byte j=1;j<=n;++j)
			cin>>lp.a[i][j];
		cin>>lp.b[i];
		if(lp.b[i]<=lp.b[min]) min=i;
		lp.a[i][n+i]=1;
	}
	lp.a[m+1][n+m+1]=1;
	for(byte i=1;i<=n+m+1;++i) lp.id[i]=lp.pos[i]=i;
	if(lp.b[min].neg==-1){
		ld get=lp.b[min];
		get.neg=-get.neg;
		for(byte i=1;i<=m;++i) if(lp.b[i].neg==-1)
			lp.b[i]+=get,lp.a[i][0]=1;
		++m,lp.a[m][0]=1,lp.b[m]=get;
		for(byte i=1;i<=n;++i) ((LP&)(lp)).c[i]=0;
		((LP&)(lp)).c[0]=1;
		if(lp.simplex()) return -1;
		if((LP(lp)).ans+eps<=get) return puts("Infeasible"),0;
		for(int i=0;i<=n;++i) 
			if(lp.id[i]==0) return puts("Infeasible"),0;
		lp();
	}else lp.copy();
	if(lp.simplex()) return puts("Unbounded"),0;
	if(std::cout<<std::fixed<<std::setprecision(10)<<lp.ans()<<'\n',t){
		ld ans[nsize+msize];
		for(byte i=1;i<=n;++i) ans[lp.id[i]]=0;
		for(byte i=1;i<=m;++i)
			ans[lp.id[n+i]]=lp.b[i];
		for(byte i=1;i<=n;++i)
			std::cout<<std::fixed<<std::setprecision(10)<<ans[i]()<<' ';
	}
	return 0;
}
