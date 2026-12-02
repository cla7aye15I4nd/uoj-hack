//Author:Kevin Z K Y
#include <bits/stdc++.h>
#define up(a,b,c) for(register int (a)=(b);(a)<=(c);(a)++)
#define dn(a,b,c) for(int (a)=(b);(a)>=(c);(a)--)
#define fst first
#define sed second
using namespace std;namespace fast_io{
	char buf[1<<20],*p1=buf,*p2=buf,sr[1<<23],z[23],nc;
	#define gc() p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<12,stdin),p1==p2)?EOF:*p1++
	int read(){
		int x=0,y=1;
		while(nc=gc(),(nc<48||nc>57)&&nc!=-1);x=nc-48;
		while(nc=gc(),47<nc&&nc<58)x=(x<<3)+(x<<1)+(nc^48);
		return x*y;
	}};
using namespace fast_io;
namespace my{
	#define N 20
	int T,n;
	int h[N],ans;
	int Time=0;
	void dfs(int x){
		if(x>=ans||++Time>=800000)return ;
		int d=0;up(i,3,14){
			if(h[i]==0){d=0;continue;}
			d++;if(d>=5){
				up(j,i-d+1,i)h[j]--;dfs(x+1);
				up(j,i-d+1,i)h[j]++;}
		}d=0;up(i,3,14){
			if(h[i]<2){d=0;continue;}
			d++;if(d>=3){
				up(j,i-d+1,i)h[j]-=2;dfs(x+1);
				up(j,i-d+1,i)h[j]+=2;}
		}d=0;up(i,3,14){
			if(h[i]<3){d=0;continue;}
			d++;if(d>=2){
				up(j,i-d+1,i)h[j]-=3;dfs(x+1);
				up(j,i-d+1,i)h[j]+=3;}
		}up(i,2,14){
			if(h[i]<3)continue;
			if(h[i]>=3){
				h[i]-=3;up(j,2,15){
					if(h[j]<=0||j==i)continue;h[j]--;dfs(x+1);h[j]++;
				}up(j,2,14){
					if(h[j]<=1||j==i)continue;h[j]-=2;dfs(x+1);h[j]+=2;
				}h[i]+=3;
			}if(h[i]==4){
				h[i]-=4;up(j,2,15){
					if(h[j]<=0||j==i)continue;
					h[j]--;up(k,2,15){
						if(h[k]<=0)continue;h[k]--;dfs(x+1);h[k]++;
					}h[j]++;
				}up(j,2,14){
					if(h[j]<=1||j==i)continue;
					h[j]-=2;up(k,2,14){
						if(h[k]<=1)continue;h[k]-=2;dfs(x+1);h[k]+=2;
					}h[j]+=2;
				}h[i]+=4;
			}
		}up(i,2,15)if(h[i])x++;ans=min(ans,x);
	}
	void solve(){
		T=read(),n=read();
		while(T--){Time=0;
			up(i,0,19)h[i]=0;
			up(i,1,n){
				int x,y;x=read(),y=read();
				if(x==1)h[14]++;
				else if(x==0)h[15]++;
				else h[x]++;
			}
			ans=114514191;dfs(0);cout<<ans<<'\n';
		}
	}
}
int main(){
	ios::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	my::solve();return 0;
}
