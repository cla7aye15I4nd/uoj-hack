#include<cstdio>
#include<cmath>
#include<cstring>
#include<cstdlib>
#include<climits>
#include<algorithm>
using namespace std;
int n,a[30],t,i,b,ans,f[20],dp[25][15][10][10],g[5],j,k,l;
inline void chai(int i,int j,int k,int l){
	if(j)dp[i+2][j-1][k][l]=min(dp[i+2][j-1][k][l],dp[i][j][k][l]);
	if(k){
		dp[i+3][j][k-1][l]=min(dp[i+3][j][k-1][l],dp[i][j][k][l]);
		dp[i+1][j+1][k-1][l]=min(dp[i+1][j+1][k-1][l],dp[i][j][k][l]);
	}
	if(l){
		dp[i+4][j][k][l-1]=min(dp[i+4][j][k][l-1],dp[i][j][k][l]);
		dp[i+1][j][k+1][l-1]=min(dp[i+1][j][k+1][l-1],dp[i][j][k][l]);
		dp[i+2][j+1][k][l-1]=min(dp[i+2][j+1][k][l-1],dp[i][j][k][l]);
		dp[i][j+2][k][l-1]=min(dp[i][j+2][k][l-1],dp[i][j][k][l]);
	}
}
inline void make_dp(int sum){
	memset(g,0,sizeof(g));
	for(int k=1;k<15;k++)g[f[k]]++;
	g[1]+=f[0];
	if(sum+1<dp[g[1]][g[2]][g[3]][g[4]])dp[g[1]][g[2]][g[3]][g[4]]=sum+1,chai(g[1],g[2],g[3],g[4]);
}
inline void update(int a,int b,int c,int d){if(dp[i][j][k][l]+1<dp[a][b][c][d])dp[a][b][c][d]=dp[i][j][k][l]+1,chai(a,b,c,d);}
void dfs(int sum){
	for(int i=3;i<11;i++)
	 		if(f[i]>0&&f[i+1]>0&&f[i+2]>0&&f[i+3]>0){
	 		 	f[i]--;f[i+1]--;f[i+2]--;f[i+3]--;
	 		 	for(int j=i+4;j<=15;j++)
	 		 			if(f[j]==0){
	 		 				for(int k=j-1;k>i+3;k--)f[k]++;
	 		 				break;
	 		 			}
	 		 			else{
	 		 				f[j]--;
	 		 				make_dp(sum);
	 		 				dfs(sum+1);
	 		 			}
	 			f[i]++;f[i+1]++;f[i+2]++;f[i+3]++;
	 		}
	for(int i=3;i<14;i++)
  		if(f[i]>2){
  		 	f[i]-=3;
  		 	for(int j=i+1;j<=15;j++)
  		 			if(f[j]<3){
  		 				for(int k=j-1;k>i;k--)f[k]+=3;
 		 				break;
  		 			}
  		 			else{
  		 				f[j]-=3;
  		 				make_dp(sum);
  		 				dfs(sum+1);
  		 			}
		    f[i]+=3;
  		}
	for(int i=3;i<13;i++)
  		if(f[i]>=2&&f[i+1]>=2){
  		 	f[i]-=2;
  		 	f[i+1]-=2;
  		 	for(int j=i+2;j<=15;j++)
  		 			if(f[j]<2){
  		 				for(int k=j-1;k>i+1;k--)f[k]+=2;
 					    break;
  		 			}
  		 			else{
  		 				f[j]-=2;
  		 				make_dp(sum);
  		 				dfs(sum+1);
  		 			}
		    f[i]+=2;
		    f[i+1]+=2;
  		}
}
int main(){
	for(scanf("%d%d",&t,&n);t--;){
		memset(f,0,sizeof(f));
		for(i=1;i<=n;i++){
	        scanf("%d%d",&a[i],&b);
	        if(a[i]==1)f[14]++;
	        else f[a[i]]++;
		}
		memset(dp,1,sizeof(dp));
		dfs(0);
		make_dp(-1);
		for(l=g[4];l>=0;l--)
for(k=g[3]+g[4];k>=0;k--)
for(j=g[2]+g[3]+g[4];j>=0;j--)
for(i=g[1]+g[2]+g[3]+g[4];i>=0;i--)
					{
if(dp[i][j][k][l]<10000)chai(i,j,k,l);else continue;
						if(l){
							update(i,j,k,l-1);
							if(j){
								update(i,j-1,k,l-1);
								if(j>1)update(i,j-2,k,l-1);
							}
							if(i>1)update(i-2,j,k,l-1);
						}
						if(k){
							update(i,j,k-1,l);
							if(j)update(i,j-1,k-1,l);
							if(i)update(i-1,j,k-1,l);
						}
						if(j)update(i,j-1,k,l);
						if(i)update(i-1,j,k,l);
					}
		if(f[0]>1)dp[0][0][0][0]=min(dp[2][0][0][0]+1,dp[0][0][0][0]);
		if(dp[0][0][0][0]>=10)putchar('1'),putchar(dp[0][0][0][0]-10+'0'),putchar('\n');
		else putchar(dp[0][0][0][0]+'0'),putchar('\n');
	}
	return 0;
}
