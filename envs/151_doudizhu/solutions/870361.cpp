#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf=1LL<<60;
const int N=24;
int t,n,a[N],ans;
void dfs(int x){
	if (x>=ans) return;
	int y=0;
	for (int i=2;i<=15;i++) if (a[i]) ++y;
	if (x+(y>0)>=ans) return;
	ans=min(ans,x+y);
	int cnt=0;
	for (int i=3;i<=14;i++){
		if (a[i]){
			++cnt;
			if (cnt>=5){
				for (int j=i;j>=i-cnt+1;j--) a[j]--;
				dfs(x+1);
				for (int j=i;j>=i-cnt+1;j--) a[j]++;
			}
		}
		else cnt=0;
	}
	cnt=0;
	for (int i=3;i<=14;i++){
		if (a[i]>=2){
			++cnt;
			if (cnt>=3){
				for (int j=i;j>=i-cnt+1;j--) a[j]-=2;
				dfs(x+1);
				for (int j=i;j>=i-cnt+1;j--) a[j]+=2;
			}
		}
		else cnt=0;
	}
	cnt=0;
	for (int i=3;i<=14;i++){
		if (a[i]>=3){
			++cnt;
			if (cnt>=2){
				for (int j=i;j>=i-cnt+1;j--) a[j]-=3;
				dfs(x+1);
				for (int j=i;j>=i-cnt+1;j--) a[j]+=3;
			}
		}
		else cnt=0;
	}
	int l=0,c[N];
	for (int i=2;i<=14;i++){
		if (a[i]<=2) continue;
		a[i]-=3;
		int pre=-1;
		for (int j=2;j<=15;j++){
			if (a[j]<1||i==j||a[j]==pre) continue;
			a[j]--;
			dfs(x+1);
			a[j]++;
			pre=a[j];
		}
		pre=-1;
		for (int j=2;j<=14;j++){
			if (a[j]<2||i==j||a[j]==pre) continue;
			a[j]-=2;
			dfs(x+1);
			a[j]+=2;
			pre=a[j];
		}
		a[i]+=3;
		if (a[i]==4){
			a[i]=0;
			for (int j=2;j<=15;j++){
				if (a[j]<1||i==j) continue;
				--a[j];
				if (a[j]) c[++l]=j;
				for (int k=1;k<=l;k++){
					--a[c[k]];
					dfs(x+1);
					++a[c[k]];
				}
				if (!a[j]) c[++l]=j;
				++a[j];
			}
			l=0;
			for (int j=2;j<=14;j++){
				if (a[j]<2||i==j) continue;
				a[j]-=2;
				if (a[j]==2) c[++l]=j;
				for (int k=1;k<=l;k++){
					a[c[k]]-=2;
					dfs(x+1);
					a[c[k]]+=2;
				}
				if (a[j]<2) c[++l]=j;
				a[j]+=2;
			}
			a[i]=4;
		}
	}
}
int main(){
	scanf("%d%d",&t,&n);
	for (;t--;){
		ans=14;
		for (int i=1,x,y;i<=n;i++){
			scanf("%d%d",&x,&y);
			if (x==0) ++a[15];
			else if (x==1) ++a[14];
			else ++a[x];
		}
		dfs(0);
		printf("%d\n",ans);
		for (int i=2;i<=15;i++) a[i]=0;
	}
	return 0;
}
