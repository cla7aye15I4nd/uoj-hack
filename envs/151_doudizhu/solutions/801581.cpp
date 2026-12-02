#include <bits/stdc++.h>
using namespace std;
int T,n,p[20],ans;
int awa;
void dfs(int x){
    if(x>=ans) return;
    if(++awa>1e6) return;
	int s=0;
	for(int i=3;i<=14;i++){
		if(p[i]==0) s=0;
		else{
			s++;
			if(s>=5){
				for(int j=i;j>=i-s+1;j--) p[j]--;
				dfs(x+1);
				for(int j=i;j>=i-s+1;j--) p[j]++;
			}
		}
	}//单顺子
	s=0;
	for(int i=3;i<=14;i++){
		if(p[i]<2) s=0;
		else{
			s++;
			if(s>=3){
				for(int j=i;j>=i-s+1;j--) p[j]-=2;
				dfs(x+1);
				for(int j=i;j>=i-s+1;j--) p[j]+=2;
			}
		}
	}//双顺子
	s=0;
	for(int i=3;i<=14;i++){
		if(p[i]<3) s=0;
		else{
			s++;
			if(s>=2){
				for(int j=i;j>=i-s+1;j--) p[j]-=3;
				dfs(x+1);
				for(int j=i;j>=i-s+1;j--) p[j]+=3;
			}
		}
	}//三顺子
	for(int i=2;i<=14;i++){
		if(p[i]>=3){
			p[i]-=3;
			for(int j=2;j<=15;j++){
				if(p[j]&&i!=j){
					p[j]--;
					dfs(x+1);
					p[j]++;
				}
			}//三带一
			for(int j=2;j<=14;j++){
				if(p[j]>=2&&i!=j){
					p[j]-=2;
					dfs(x+1);
					p[j]+=2;
				}
			}//三带二
			p[i]+=3;
			if(p[i]>3){
				p[i]-=4;
				for(int j=2;j<=15;j++){
					if(p[j]){
						p[j]--;	
						for(int k=2;k<=15;k++){
							if(p[k]){
								p[k]--;
								dfs(x+1);
								p[k]++;
							}
						}
						p[j]++;
					}
				}//四带二
				for(int j=2;j<=14;j++){
					if(p[j]>=2){
						p[j]-=2;	
						for(int k=2;k<=14;k++){
							if(p[k]>=2){
								p[k]-=2;
								dfs(x+1);
								p[k]+=2;
							}
						}
						p[j]+=2;
					}
				}//四带二对
				p[i]+=4;	
			}
		}
	}
	for(int i=2;i<=15;i++)
		if(p[i]) x++;
	ans=min(ans,x);
}
int main(){
	scanf("%d%d",&T,&n);
	while(T--){
		ans=INT_MAX;
        awa=0;
		memset(p,0,sizeof(p));
		for(int i=1;i<=n;i++){
			int a,b;
			scanf("%d%d",&a,&b);
			if(a==1) p[14]++;
			else if(a==0) p[15]++;
			else p[a]++;
		}
		dfs(0);
		printf("%d\n",ans);
	}
	return 0;
}
