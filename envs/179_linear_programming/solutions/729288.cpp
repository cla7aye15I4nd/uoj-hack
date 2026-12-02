#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const int S=64;
struct integer{
	mutable unsigned a[S];
	integer(int i=0):a(){
		a[0]=i;
	}
	unsigned &operator[](int i)const{
		return a[i];
	}
};
const unsigned mask=(1u<<31)-1;
bool operator<(const integer &a,const integer &b){
	for(int i=S-1;i>=0;--i)
		if(a[i]!=b[i])
			return a[i]<b[i];
	return false;
}
integer operator<<(const integer &a,int b){
	integer r;
	int quo=b/31,rem=b%31;
	r[quo]=((a[0]<<rem)&mask);
	for(int i=quo+1;i<S;++i)
		r[i]=(((a[i-quo]<<rem)|(a[i-quo-1]>>(31-rem)))&mask);
	return r;
}
void operator+=(integer &a,const integer &b){
	unsigned s=0;
	for(int i=0;i<S;++i){
		s+=a[i]+b[i];
		a[i]=(s&mask);
		s>>=31;
	}
}
integer operator+(integer a,const integer &b){
	a+=b;
	return a;
}
void operator-=(integer &a,const integer &b){
	int s=0;
	for(int i=0;i<S;++i){
		s+=a[i]-b[i];
		a[i]=(s&mask);
		s>>=31;
	}
}
integer operator-(integer a,const integer &b){
	a-=b;
	return a;
}
integer operator*(const integer &a,const integer &b){
	integer r;
	for(int i=0;i<S;++i){
		if(a[i]==0)
			continue;
		ull s=0;
		for(int j=i;j<S;++j){
			s+=(ull)a[i]*b[j-i]+r[j];
			r[j]=(s&mask);
			s>>=31;
		}
	}
	return r;
}
integer operator/(integer a,const integer &b){
	integer r;
	int high;
	for(high=S*31-1;high>=0;--high)
		if((b[high/31]>>(high%31))&1)
			break;
	assert(high>=0);
	bool any=false;
	for(int cur=S*31-1-high;cur>=0;--cur){
		if(!any&&((a[(cur+high)/31]>>((cur+high)%31))&1)==0)
			continue;
		any=true;
		integer s=(b<<cur);
		if(!(a<s)){
			a-=s;
			r[cur/31]|=(1u<<(cur%31));
		}
	}
	return r;
}
struct fixed_point{
	bool sign;
	integer i;
	fixed_point(int i=0):fixed_point(i<0,integer(abs(i))<<(S/4*31)){
	}
	fixed_point(bool sign,integer i):sign(sign),i(i){
	}
};
fixed_point operator+(const fixed_point &a,const fixed_point &b){
	if(a.sign!=b.sign){
		if(a.i<b.i)
			return fixed_point(b.sign,b.i-a.i);
		else
			return fixed_point(a.sign,a.i-b.i);
	}
	return fixed_point(a.sign,a.i+b.i);
}
fixed_point operator-(const fixed_point &a,const fixed_point &b){
	return a+fixed_point(!b.sign,b.i);
}
void operator-=(fixed_point &a,const fixed_point &b){
	a=a-b;
}
fixed_point operator-(const fixed_point &a){
	return fixed_point(!a.sign,a.i);
}
void operator/=(fixed_point &a,const fixed_point &b){
	a.sign^=b.sign;
	a.i=(a.i<<(S/4*31))/b.i;
}
fixed_point operator*(const fixed_point &a,const fixed_point &b){
	fixed_point r;
	r.sign=(a.sign^b.sign);
	memcpy(r.i.a, (a.i*b.i).a+S/4, sizeof(unsigned)*(S/2));
	return r;
}
fixed_point operator/(fixed_point a,const fixed_point &b){
	a/=b;
	return a;
}
bool operator<(const fixed_point &a,const fixed_point &b){
	if(a.sign!=b.sign)
		return a.sign;
	if(a.sign)
		return b.i<a.i;
	else
		return a.i<b.i;
}
istream &operator>>(istream &in,fixed_point &val){
	int i;
	in>>i;
	val.sign=(i<0);
	val.i=(integer(abs(i))<<(S/4*31));
	return in;
}
ostream &operator<<(ostream &out,const fixed_point &val){
	long double r=0;
	for(int i=S-1;i>=0;--i)
		r=r*(1u<<31)+val.i[i];
	for(int i=0;i<S/4;++i)
		r/=(1u<<31);
	return out<<((val.sign?-1:1)*r);
}
fixed_point eps=fixed_point(false,integer(1)<<(S/8*31));
int n,m,t;
fixed_point a[22][22];
int id[42];
fixed_point ans[42];
void pivot(int e, int l){
	swap(id[m+e],id[l]);
	for(int i=0;i<=n+1;++i)
		if(i!=e)
			a[l][i]/=a[l][e];
	a[l][e]=1/a[l][e];
	for(int i=0;i<=m+1;++i)
		if(i!=l){
			for(int j=0;j<=n+1;++j)
				if(j!=e)
					a[i][j]-=a[i][e]*a[l][j];
			a[i][e]=-a[i][e]*a[l][e];
		}
}
bool simplex(int obj, int pin){
	while(true){
		int e=0;
		for(int i=1;i<=n+1;++i)
			if(eps<a[obj][i]&&id[m+i]!=pin&&(e==0||id[m+i]>id[m+e]))
				e=i;
		if(e==0)
			return true;
		int l=0;
		for(int i=1;i<=m;++i)
			if(eps<a[i][e]&&(l==0||a[i][0]/a[i][e]<a[l][0]/a[l][e]-eps||(a[i][0]/a[i][e]<a[l][0]/a[l][e]+eps&&id[i]>id[l])))
				l=i;
		if(l==0)
			return false;
		pivot(e,l);
	}
}
int main(){
	cin>>n>>m>>t;
	for(int i=1;i<=n;++i)
		cin>>a[0][i];
	for(int i=1;i<=m;++i){
		for(int j=1;j<=n;++j)
			cin>>a[i][j];
		cin>>a[i][0];
		a[i][n+1]=-1;
	}
	a[m+1][n+1]=-1;
	iota(id,id+m+n+2,0);
	int least=0;
	for(int i=1;i<=m;++i)
		if(a[i][0]<a[least][0])
			least=i;
	if(least!=0){
		pivot(n+1,least);
		assert(simplex(m+1,0));
		assert(-eps<a[m+1][0]);
		if(eps<a[m+1][0]){
			puts("Infeasible");
			return 0;
		}
		int pos=find(id+1,id+m+1,n+m+1)-id;
		if(pos!=m+1)
			for(int i=1; i<=n+1; ++i)
				if(eps<a[pos][i]){
					pivot(i,pos);
					break;
				}
	}
	if(!simplex(0,m+n+1))
		puts("Unbounded");
	else{
		cout.precision(10);
		cout<<-a[0][0]<<endl;
		if(t){
			for(int i=1;i<=m;++i)
				ans[id[i]]=a[i][0];
			for(int i=1;i<=n;++i)
				cout<<ans[m+i]<<" ";
			cout<<endl;
		}
	}
}
