#include<iostream>
#include<cstdio>
#include<array>
#include<unordered_map>
#define ll long long
#define LL unsigned long long
using namespace std;
int T,n,cd[15],x,y;
unordered_map<LL,int> mp;
inline int get(int x){if(x==0)return -1;if(x==1)return 11;if(x==2)return 12;return x-3;}
int dfs(){
	LL cnt=0;
	for(int i=0;i<15;++i)
		cnt=cnt*5+cd[i];
	unordered_map<LL,int>::iterator it=mp.find(cnt);
	if(it!=mp.end())
		return it->second;
	int ft=-1;
	for(int i=0;i<15;++i){
		if(cd[i]){
			ft=i;
			break;
		}
	}
	if(ft==-1)
		return 0;
	int ret=n;
	auto atm=[&](const array<int,15> &nd){
		if(!nd[ft])
			return;
		for(int i=0;i<15;++i){
			if(nd[i]>cd[i])
				return;
		}
		for(int i=0;i<15;++i)
			cd[i]-=nd[i];
		ret=min(ret,dfs()+1);
		for(int i=0;i<15;++i)
			cd[i]+=nd[i];
		return;
	};
	array<int,15> nd;
	for(int i=0;i<15;++i){
		if(cd[i]>=1){
			nd.fill(0);
			nd[i]=1;
			atm(nd);
		}
		if(cd[i]>=2){
			nd.fill(0);
			nd[i]=2;
			atm(nd);
		}
		if(cd[i]>=3){
			nd.fill(0);
			nd[i]=3;
			atm(nd);
		}
		if(cd[i]>=4){
			nd.fill(0);
			nd[i]=4;
			atm(nd);
		}
	}
	for(int tr=0;tr<13;++tr){
		if(cd[tr]<3)
			continue;
		for(int oe=0;oe<15;++oe){
			if(cd[oe]<1||oe==tr)
				continue;
			nd.fill(0);
			nd[oe]=1;
			nd[tr]=3;
			atm(nd);
		}
	}
	for(int tr=0;tr<13;++tr){
		if(cd[tr]<3)
			continue;
		for(int tw=0;tw<15;++tw){
			if(cd[tw]<2||tw==tr)
				continue;
			nd.fill(0);
			nd[tw]=2;
			nd[tr]=3;
			atm(nd);
		}
	}
	for(int fr=0;fr<13;++fr){
		if(cd[fr]<4)
			continue;
		for(int x=0;x<15;++x){
			if(x==fr||cd[x]<1)
				continue;
			for(int y=x;y<15;++y){
				if(y==fr||cd[y]<1)
					continue;
				nd.fill(0);
				nd[fr]=4;
				nd[x]++,nd[y]++;
				atm(nd);
			}
		}
	}
	for(int fr=0;fr<13;++fr){
		if(cd[fr]<4)
			continue;
		for(int x=0;x<15;++x){
			if(x==fr||cd[x]<2)
				continue;
			for(int y=x;y<15;++y){
				if(y==fr||cd[y]<2)
					continue;
				if(x==y){
					if(cd[x]<4)
						continue;
					nd.fill(0);
					nd[fr]=4;
					nd[x]=4;
					atm(nd);
				}
				else{
					nd.fill(0);
					nd[fr]=4;
					nd[x]=2,nd[y]=2;
					atm(nd);
				}
			}
		}
	}
	for(int len=5;len<13;++len){
		for(int st=0;st+len<13;++st){
			bool flag=1;
			nd.fill(0);
			for(int i=st;i<st+len;++i){
				nd[i]=1;
				if(cd[i]<1){
					flag=0;
					break;
				}
			}
			if(flag)
				atm(nd);
		}
	}
	for(int len=3;len<12;++len){
		for(int st=0;st+len<13;++st){
			bool flag=1;
			nd.fill(0);
			for(int i=st;i<st+len;++i){
				nd[i]=2;
				if(cd[i]<2){
					flag=0;
					break;
				}
			}
			if(flag)
				atm(nd);
		}
	}
	for(int len=2;len<8;++len){
		for(int st=0;st+len<13;++st){
			bool flag=1;
			nd.fill(0);
			for(int i=st;i<st+len;++i){
				nd[i]=3;
				if(cd[i]<3){
					flag=0;
					break;
				}
			}
			if(flag)
				atm(nd);
		}
	}
	if(cd[13]>=1&&cd[14]>=1){
		nd.fill(0);
		nd[13]=1;
		nd[14]=1;
		atm(nd);
	}
	return mp[cnt]=ret;
}
int main(){
	scanf("%d%d",&T,&n);
	for(;T--;){
		mp.clear();
		for(int i=0;i<15;++i)
			cd[i]=0;
		for(int i=1;i<=n;++i){
			scanf("%d%d",&x,&y);
			if(x==0){
				if(y==1)
					cd[13]++;
				else
					cd[14]++;
			}
			else
				cd[get(x)]++;
		}
		printf("%d\n",dfs());
	}
	return 0;
}
