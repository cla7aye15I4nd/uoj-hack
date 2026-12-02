// #pragma GCC optimize(2)
#include<bits/stdc++.h>
using namespace std;
using ull=unsigned long long;
const ull bs=31;
int t,n,c[16],ans;
unordered_map<ull,int>mp;
bool flag,f2,f3,f4;
void dfs(int x,int pai);
void rocket(int x,int pai);
void bomb(int x,int pai);
void single(int x,int pai);
void pairs(int x,int pai);
void trible(int x,int pai);
void tr_s(int x,int pai);
void tr_p(int x,int pai);
void straight(int x,int pai);
void p_straight(int x,int pai);
void t_straight(int x,int pai);
void fo_p(int x,int pai);
ull state();
void work(){
	mp.clear();
	memset(c,0,sizeof c);
	for(int i=1;i<=n;i++){
		int a,b;cin>>a>>b;
		if(!a)c[13+b]++;
		else c[a]++;
	}
	ans=n;
	flag=c[14]&c[15];
	f2=f3=f4=0;
	for(int i=3;i<=11;i++)f2|=(c[i]>1&&c[i+1]>1&&c[i+2]>1);
	f2|=(c[12]>1&&c[13]>1&&c[1]>1);
	for(int i=3;i<=12;i++)f3|=(c[i]>2&&c[i+1]>2);
	f3|=(c[13]>2&&c[1]>2);
	for(int i=1;i<=13;i++)f4|=(c[i]>3);
	// if(flag)rocket(1,n);
	// else 
    dfs(1,n);
	cout<<ans<<'\n';
}
int main(){
	// ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t>>n;
	while(t--)work();
	return 0;
}
ull state(){
	ull s=0;
	for(int i=1;i<=15;i++)s=s*bs+c[i];
	return s;
}
void dfs(int x,int pai){
	if(!pai){
		ans=min(ans,x-1);
		return;
	}
	ull t=state();
	// if(x>=ans)return;
	if(mp.count(t)&&x>=mp[t])return;
	mp[t]=x;
	ans=min(ans,x-1+pai);
	if(pai>=5)tr_p(x,pai);
	if(pai>=4)tr_s(x,pai);
	if(f4&&pai>=6)fo_p(x,pai);
	if(f2&&pai>=6)p_straight(x,pai);
	if(f3&&pai>=6)t_straight(x,pai);
	if(pai>=5)straight(x,pai);
	if(f4&&pai>=4)bomb(x,pai);
	if(pai>=3)trible(x,pai);
	if(pai>=2)pairs(x,pai);
	// single(x,pai);
	if(flag)rocket(x,pai);
}
void rocket(int x,int pai){
	if(c[14]&&c[15]){
		c[14]--;
		c[15]--;
		dfs(x+1,pai-2);
		c[14]++;
		c[15]++;
	}
}
void bomb(int x,int pai){
	for(int i=1;i<=13;i++)
		if(c[i]==4){
			c[i]=0;
			dfs(x+1,pai-4);
			c[i]=4;
		}
}
void single(int x,int pai){
	for(int i=1;i<=15;i++)
		if(c[i]){
			c[i]--;
			dfs(x+1,pai-1);
			c[i]++;
		}
}
void pairs(int x,int pai){
	for(int i=1;i<=13;i++)
		if(c[i]>1){
			c[i]-=2;
			dfs(x+1,pai-2);
			c[i]+=2;
		}
}
void trible(int x,int pai){
	for(int i=1;i<=13;i++)
		if(c[i]>2){
			c[i]-=3;
			dfs(x+1,pai-3);
			c[i]+=3;
		}
}
void tr_s(int x,int pai){
	for(int i=1;i<=13;i++)
		if(c[i]>2){
			c[i]-=3;
			for(int j=1;j<=15;j++){
				if(!c[j]||i==j)continue;
				c[j]--;
				dfs(x+1,pai-4);
				c[j]++;
			}
			c[i]+=3;
		}
}
void tr_p(int x,int pai){
	for(int i=1;i<=13;i++)
		if(c[i]>2){
			c[i]-=3;
			for(int j=1;j<=15;j++){
				if(c[j]<2||i==j)continue;
				c[j]-=2;
				dfs(x+1,pai-5);
				c[j]+=2;
			}
			c[i]+=3;
		}
}
void straight(int x,int pai){
	for(int i=3;i<=10;i++){
		bool flag=1;
		for(int j=i,k=1;k<=5;j=j%13+1,k++)
			if(!c[j]){
				flag=0;
				break;
			}
		if(!flag)continue;
		int j,k;
		for(j=i,k=1;k<=5;j=j%13+1,k++)c[j]--;
		dfs(x+1,pai-k+1);
		for(;j!=2;j=j%13+1,k++){
			if(!c[j])break;
			c[j]--;
			dfs(x+1,pai-k);
		}
		j=(j+11)%13+1;
		for(;j!=i;j=(j+11)%13+1)c[j]++;
		c[i]++;
	}
}
void p_straight(int x,int pai){
	for(int i=3;i<=12;i++){
		bool flag=1;
		for(int j=i,k=1;k<=3;j=j%13+1,k++)
			if(c[j]<2){
				flag=0;
				break;
			}
		if(!flag)continue;
		int j,k;
		for(j=i,k=1;k<=3;j=j%13+1,k++)c[j]-=2;
		dfs(x+1,pai-2*(k-1));
		for(;j!=2;j=j%13+1,k++){
			if(c[j]<2)break;
			c[j]-=2;
			dfs(x+1,pai-2*k);
		}
		j=(j+11)%13+1;
		for(;j!=i;j=(j+11)%13+1)c[j]+=2;
		c[i]+=2;
	}
}
void t_straight(int x,int pai){
	for(int i=3;i<=13;i++){
		bool flag=1;
		for(int j=i,k=1;k<=2;j=j%13+1,k++)
			if(c[j]<3){
				flag=0;
				break;
			}
		if(!flag)continue;
		int j,k;
		for(j=i,k=1;k<=2;j=j%13+1,k++)c[j]-=3;
		dfs(x+1,pai-3*(k-1));
		for(;j!=2;j=j%13+1,k++){
			if(c[j]<3)break;
			c[j]-=3;
			dfs(x+1,pai-3*k);
		}
		j=(j+11)%13+1;
		for(;j!=i;j=(j+11)%13+1)c[j]+=3;
		c[i]+=3;
	}
}
void fo_p(int x,int pai){
	for(int i=1;i<=13;i++){
		if(c[i]<4)continue;
		c[i]-=4;
		for(int j=1;j<=15;j++)
			for(int k=1;k<=15;k++){
				if(j!=k&&c[j]>1&&c[k]>1){
					c[j]-=2,c[k]-=2;
					dfs(x+1,pai-8);
					c[j]+=2,c[k]+=2;
				}
				if(j==k&&c[j]>3){
					c[j]-=2,c[k]-=2;
					dfs(x+1,pai-8);
					c[j]+=2,c[k]+=2;
				}
				if(j!=k&&c[j]&&c[k]){
					c[j]--,c[k]--;
					dfs(x+1,pai-6);
					c[j]++,c[k]++;
				}
				if(j==k&&c[j]>1){
					c[j]--,c[k]--;
					dfs(x+1,pai-6);
					c[j]++,c[k]++;
				}
			}
		c[i]+=4;
	}
}
