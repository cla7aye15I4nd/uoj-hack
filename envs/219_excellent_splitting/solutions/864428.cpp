#include<iostream>
#include<cstdio>
#include<cstring>
#include<string>
#include<cmath>
#include<iomanip>
#include<algorithm>
#include<set>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#include<limits.h>
#include<list>
#include<typeinfo>
#include<array>
using namespace std;
template < typename T > void IntRead(T &a) { a = 0; unsigned long long A = 0; bool sign = 0; char ch = getchar(); while(!(ch >= 48 && ch <= 57) && ch != EOF) { if(ch == '-') sign = 1; ch = getchar(); } while(ch >= 48 && ch <= 57) { A = (A << 1) + (A << 3) + (ch - 48); ch = getchar(); } a = A; if(sign) a = -a; }
template < typename T > void IntWrite(T a) { char st[40]; int top = 0; if(a < 0) { putchar('-'); a *= -1; } unsigned long long A = a; do { st[++top] = (A % 10 + 48); A /= 10; } while(A != 0); while(top != 0) putchar(st[top--]); }
template < typename T > void read(T &a) { if(typeid(a) == typeid(char)) cin >> a; else if(typeid(a) == typeid(unsigned char)) cin >> a; else if(typeid(a) == typeid(short)) scanf("%hd" , &a); else if(typeid(a) == typeid(unsigned short)) scanf("%hu" , &a); else if(typeid(a) == typeid(int)) scanf("%d" , &a); else if(typeid(a) == typeid(unsigned int)) scanf("%u" , &a); else if(typeid(a) == typeid(long)) scanf("%ld" , &a); else if(typeid(a) == typeid(unsigned long)) scanf("%lu" , &a); else if(typeid(a) == typeid(long long)) scanf("%lld" , &a); else if(typeid(a) == typeid(unsigned long long)) scanf("%llu" , &a); else if(typeid(a) == typeid(float)) scanf("%f" , &a); else if(typeid(a) == typeid(double)) scanf("%lf" , &a); else if(typeid(a) == typeid(long double)) scanf("%Lf" , &a); else cin >> a; }
template < typename T > void readarray(T a[] , int start , int len) { for(int i = start ; i < start + len ; read(a[i]) , i++); }
template < typename T , typename ... L > void read(T &a , L && ... b) { read(a); read(b ...); }
template < typename T > void print(T a) { if(typeid(a) == typeid(char)) cout << a; else if(typeid(a) == typeid(unsigned char)) cout << a; else if(typeid(a) == typeid(short)) printf("%hd" , a); else if(typeid(a) == typeid(unsigned short)) printf("%hu" , a); else if(typeid(a) == typeid(int)) printf("%d" , a); else if(typeid(a) == typeid(unsigned int)) printf("%u" , a); else if(typeid(a) == typeid(long)) printf("%ld" , a); else if(typeid(a) == typeid(unsigned long)) printf("%lu" , a); else if(typeid(a) == typeid(long long)) printf("%lld" , a); else if(typeid(a) == typeid(unsigned long long)) printf("%llu" , a); else if(typeid(a) == typeid(float)) printf("%f" , a); else if(typeid(a) == typeid(double)) printf("%lf" , a); else if(typeid(a) == typeid(long double)) printf("%Lf" , a); else cout << a; }
template < typename T , typename ... L > void print(T a , L ... b) { print(a); print(b ...); }
template < typename T , typename L > void printarray(T a[] , int start , int len , L x) { for(int i = start ; i < start + len ; print(a[i] , x) , i++); }
template < typename T > void printarray(T a[] , int start , int len) { for(int i = start ; i < start + len ; print(a[i]) , i++); }
template < typename T > void printsp(T a) { print(a); print(' ');}
template < typename T , typename ... L > void printsp(T a , L ... b) { printsp(a); printsp(b ...); }
template < typename T > void printnl(T a) { print(a); print('\n');}
template < typename T , typename ... L > void printnl(T a , L ... b) { printnl(a); printnl(b ...); }
long long ksm(long long a , long long b , long long p , long long ans = 1) { while(b) { if(b & 1) (ans *= a) %= p; (a *= a) %= p; b >>= 1; } return ans; }
long long n , m , p;
char s[60005];
int sa[60005] , rk[60005] , oldrk[60005];
int id[60005] , t[60005];
long long height[60005];
void calc()
{
	for(int i = 1 ; i <= n ; i++)
	{
		t[rk[i] = s[i]]++;
	}
	for(int i = 1 ; i <= m ; i++)
	{
		t[i] += t[i - 1];
	}
	for(int i = n ; i >= 1 ; i--)
	{
		sa[t[rk[i]]--] = i;
	}
	for(int w = 1 ; ; w <<= 1 , m = p)
	{
		int cur = 0;
		for(int i = n ; i + w > n ; i--)
		{
			id[++cur] = i;
		}
		for(int i = 1 ; i <= n ; i++)
		{
			if(sa[i] > w)
			{
				id[++cur] = sa[i] - w;
			}
		}
		memset(t , 0 , sizeof(t));
		for(int i = 1 ; i <= n ; i++)
		{
			t[rk[i]]++;
		}
		for(int i = 1 ; i <= m ; i++)
		{
			t[i] += t[i - 1];
		}
		for(int i = n ; i >= 1 ; i--)
		{
			sa[t[rk[id[i]]]--] = id[i];
		}
		p = 0;
		for(int i = 1 ; i <= n ; i++)
		{
			oldrk[i] = rk[i];
		}
		for(int i = 1 ; i <= n ; i++)
		{
			if(oldrk[sa[i]] != oldrk[sa[i - 1]])
			{
				rk[sa[i]] = ++p;
			}
			else if(oldrk[sa[i] + w] != oldrk[sa[i - 1] + w])
			{
				rk[sa[i]] = ++p;
			}
			else
			{
				rk[sa[i]] = p;
			}
		}
		if(p == n)
		{
			break;
		}
	}
	int k = 0;
	for(int i = 1 ; i <= n ; i++)
	{
		if(rk[i] == 1)
		{
			continue;
		}
		k = max(0 , k - 1);
		int pos = sa[rk[i] - 1];
		while(pos + k <= n && i + k <= n && s[i + k] == s[pos + k])
		{
			k++;
		}
		height[rk[i]] = k;
	}
}
void init(long long st[60005][17])
{
	for(int i = 1 ; i <= n ; i++)
	{
		st[i][0] = height[i];
	}
	for(int i = 1 ; (1 << i) <= n ; i++)
	{
		for(int j = 1 ; j + (1 << i) - 1 <= n ; j++)
		{
			st[j][i] = min(st[j][i - 1] , st[j + (1 << (i - 1))][i - 1]);
		}
	}
}
long long get(int l , int r , long long st[60005][17])
{
	int D = 0;
	while((1 << D) <= r - l + 1)
	{
		D++;
	}
	D--;
	return min(st[l][D] , st[r - (1 << D) + 1][D]);
}
long long st1[60005][17];
long long st2[60005][17];
int rk1[60005] , rk2[60005];
int lcp(int l , int r)
{
	if(l == r)
	{
		return n - l + 1;
	}
	l = rk1[l] , r = rk1[r];
	if(l > r)
	{
		swap(l , r);
	}
	return get(l + 1 , r , st1);
}
int lcs(int l , int r)
{
	l = n - l + 1;
	r = n - r + 1;
	if(l == r)
	{
		return l;
	}
	l = rk2[l] , r = rk2[r];
	if(l > r)
	{
		swap(l , r);
	}
	return get(l + 1 , r , st2);
}
long long lft[60005] , rgt[60005];
void solve()
{
	memset(s , 0 , sizeof(s));
	memset(st1 , 0 , sizeof(st1));
	memset(st2 , 0 , sizeof(st2));
	memset(rk1 , 0 , sizeof(rk1));
	memset(rk2 , 0 , sizeof(rk2));
	cin >> s + 1;
	n = strlen(s + 1);
	m = 'z';
	memset(sa , 0 , sizeof(sa));
	memset(rk , 0 , sizeof(rk));
	memset(oldrk , 0 , sizeof(oldrk));
	memset(id , 0 , sizeof(id));
	memset(t , 0 , sizeof(t));
	memset(height , 0 , sizeof(height));
	calc();
	init(st1);
	for(int i = 1 ; i <= n ; i++)
	{
		rk1[i] = rk[i];
	}
	for(int i = 1 , j = n ; i < j ; i++ , j--)
	{
		swap(s[i] , s[j]);
	}
	m = 'z';
	memset(sa , 0 , sizeof(sa));
	memset(rk , 0 , sizeof(rk));
	memset(oldrk , 0 , sizeof(oldrk));
	memset(id , 0 , sizeof(id));
	memset(t , 0 , sizeof(t));
	memset(height , 0 , sizeof(height));
	calc();
	init(st2);
	for(int i = 1 ; i <= n ; i++)
	{
		rk2[i] = rk[i];
	}
	memset(lft , 0 , sizeof(lft));
	memset(rgt , 0 , sizeof(rgt));
	for(int Len = 1 ; Len <= n ; Len++)
	{
		for(int i = Len ; i + Len <= n ; i += Len)
		{
			int now1 = min(lcp(i , i + Len) , Len);
			int now2 = min(lcs(i - 1 , i + Len - 1) , Len - 1);
			if(now1 + now2 >= Len)
			{
				int lst = now1 + now2 - Len + 1;
				lft[i + Len + now1 - lst]++;
				lft[i + Len + now1]--;
				rgt[i - now2]++;
				rgt[i - now2 + lst]--;
			}
		}
	}
	for(int i = 1 ; i <= n ; i++)
	{
		lft[i] += lft[i - 1];
		rgt[i] += rgt[i - 1];
	}
	long long ans = 0;
	for(int i = 1 ; i <= n ; i++)
	{
		ans += lft[i] * rgt[i + 1];
	}
	printnl(ans);
}
signed main()
{
	int t;
	read(t);
	while(t--)
	{
		solve();
	}
	return 0;
}
