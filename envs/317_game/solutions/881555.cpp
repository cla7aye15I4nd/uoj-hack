#include<bits/stdc++.h>
using namespace std;
mt19937_64 mrand(time(0));
int n,d;
vector<pair<int,pair<int,int>>>a[50010][3][2];
char s[50010];
int m;
int dfn[50010][3][2],low[50010][3][2];
bool ins[50010][3][2];
int cnt,idx;
int bel[50010][3][2];
vector<pair<int,pair<int,int>>>p;
char ans[300010];
pair<pair<int,char>,pair<int,char>>mm[100010];
vector<int>b1;
int g,all;

void dfs(int x,int y,int z){
	dfn[x][y][z]=low[x][y][z]=++cnt;
	ins[x][y][z]=1;
	p.push_back({x,{y,z}});
	for(auto i:a[x][y][z]){
		if(!dfn[i.first][i.second.first][i.second.second]){
			dfs(i.first,i.second.first,i.second.second);
			low[x][y][z]=min(low[x][y][z],low[i.first][i.second.first][i.second.second]);
		}else if(ins[i.first][i.second.first][i.second.second]){
			low[x][y][z]=min(low[x][y][z],low[i.first][i.second.first][i.second.second]);
		}
	}if(dfn[x][y][z]==low[x][y][z]){
		idx++;
		while(1){
			auto [xx,hz]=p.back();
			auto [yy,zz]=hz;
			p.pop_back();
			ins[xx][yy][zz]=0;
			bel[xx][yy][zz]=idx;
			if(xx==x&&yy==y&&zz==z){
				break;
			}
		}
	}
}
bool solve(){
	for(int i=1;i<=n;i++)
		for(int j=0;j<=2;j++)
			for(int k=0;k<=1;k++)
				dfn[i][j][k]=low[i][j][k]=0;
	cnt=idx=0;
	int f=all;
	for(auto i:b1){
		if(f%3==0){
			a[i][0][1].push_back({i,{0,0}});
			a[i][1][0].push_back({i,{2,1}});
			a[i][2][0].push_back({i,{1,1}});
		}else if(f%3==1){
			a[i][1][1].push_back({i,{1,0}});
			a[i][0][0].push_back({i,{2,1}});
			a[i][2][0].push_back({i,{0,1}});
		}else{
			a[i][2][1].push_back({i,{2,0}});
			a[i][1][0].push_back({i,{0,1}});
			a[i][0][0].push_back({i,{1,1}});
		}f/=3;
	}
	for(int i=1;i<=n;i++)
		for(int j=0;j<=2;j++)
			for(int k=0;k<=1;k++)
				if(!dfn[i][j][k])
					dfs(i,j,k);
	bool c=1;
	f=all;
	for(int i=1;i<=n;i++){
		if(bel[i][0][1]==bel[i][0][0]||bel[i][1][1]==bel[i][1][0]||bel[i][2][1]==bel[i][2][0]){c=0;break;}
		if(s[i]!='x'){
			if(s[i]=='a'){
				if(bel[i][1][1]==bel[i][2][1]){c=0;break;}
				if(bel[i][1][1]<bel[i][2][1])ans[i]='B';
				else ans[i]='C';
			}else if(s[i]=='b'){
				if(bel[i][0][1]==bel[i][2][1]){c=0;break;}
				if(bel[i][0][1]<bel[i][2][1])ans[i]='A';
				else ans[i]='C';
			}else{ 
				if(bel[i][1][1]==bel[i][0][1]){c=0;break;}
				if(bel[i][1][1]<bel[i][0][1])ans[i]='B';
				else ans[i]='A';
			}
		}else{
			if(f%3==0){
				if(bel[i][1][1]==bel[i][2][1]){c=0;break;}
				if(bel[i][1][1]<bel[i][2][1])ans[i]='B';
				else ans[i]='C';
			}else if(f%3==1){
				if(bel[i][0][1]==bel[i][2][1]){c=0;break;}
				if(bel[i][0][1]<bel[i][2][1])ans[i]='A';
				else ans[i]='C';
			}else{ 
				if(bel[i][1][1]==bel[i][0][1]){c=0;break;}
				if(bel[i][1][1]<bel[i][0][1])ans[i]='B';
				else ans[i]='A';
			}f/=3;
		}
	}
	if(c){
		printf("%s",ans+1);
		return 1;
	}f=all;
	for(auto i:b1){
		if(f%3==0){
			a[i][0][1].pop_back();
			a[i][1][0].pop_back();
			a[i][2][0].pop_back();
		}else if(f%3==1){
			a[i][1][1].pop_back();
			a[i][0][0].pop_back();
			a[i][2][0].pop_back();
		}else{
			a[i][2][1].pop_back();
			a[i][1][0].pop_back();
			a[i][0][0].pop_back();
		}f/=3;
	}return 0;
}
int main(){
	scanf("%d%d",&n,&d);
	scanf("%s",s+1);
	scanf("%d",&m);
	for(int i=1;i<=m;i++){
		scanf("%d %c %d %c",&mm[i].first.first,&mm[i].first.second,&mm[i].second.first,&mm[i].second.second);
	}for(int i=1;i<=m;i++){
		int u=mm[i].first.second-'A',v=mm[i].second.second-'A';
		if(mm[i].first.first!=mm[i].second.first){
			a[mm[i].first.first][u][1].push_back({mm[i].second.first,{v,1}});
			a[mm[i].second.first][v][0].push_back({mm[i].first.first,{u,0}});
		}else{
			if(u!=v)a[mm[i].first.first][u][1].push_back({mm[i].first.first,{u,0}});
		}
	}for(int i=1;i<=n;i++){
		a[i][0][1].push_back({i,{1,0}});
		a[i][0][1].push_back({i,{2,0}});
		a[i][1][1].push_back({i,{0,0}});
		a[i][1][1].push_back({i,{2,0}});
		a[i][2][1].push_back({i,{0,0}});
		a[i][2][1].push_back({i,{1,0}});
	}
	for(int i=1;i<=n;i++){
		if(s[i]!='x'){
			if(s[i]=='a'){
				a[i][0][1].push_back({i,{0,0}});
				a[i][1][0].push_back({i,{2,1}});
				a[i][2][0].push_back({i,{1,1}});
				
			}else if(s[i]=='b'){
				a[i][1][1].push_back({i,{1,0}});
				a[i][0][0].push_back({i,{2,1}});
				a[i][2][0].push_back({i,{0,1}});
				
			}else{
				a[i][2][1].push_back({i,{2,0}});
				a[i][1][0].push_back({i,{0,1}});
				a[i][0][0].push_back({i,{1,1}});
			}
		}else{
			b1.push_back(i);
		}
	}g=pow(3,d);
	int c1=0,c2=0,c3=0;
	for(int i=1;i<=d;i++)c2=c2*3+1,c3=c3*3+2;
	all=c1;
	if(solve())return 0;
	all=c2;
	if(solve())return 0;
	all=c3;
	if(solve())return 0;
	int c=g<=32?g:32;
	for(int i=0;i<=c;i++){
		all=(g<=32?i:mrand()%g);
		if(solve())return 0;
	}puts("-1");
	return 0;
}
