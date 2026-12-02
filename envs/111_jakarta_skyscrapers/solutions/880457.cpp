#\
i\
n\
c\
l\
u\
d\
e\
 \
<\
b\
i\
t\
s\
/\
s\
t\
d\
c\
+\
+\
.\
h\
>
#\
d\
e\
f\
i\
n\
e\
 \
a\
k\
i\
o\
i\
 \
r\
e\
t\
u\
r\
n\
 \
0
using namespace std;

struct node{int p,pl,dis;};
deque<node>q;
int n,m,b[30001],p[30001];
vector<int>dgs[30001];
bitset<900030000>mp;
inline int get(int p,int pl){return p*30000+pl;}
void bfs(){
	for(int j=0;j<dgs[b[0]].size();j++){
		int t=dgs[b[0]][j];
		if(!mp[get(p[t],b[0])]){
			q.push_front({p[t],b[0],0});
			mp[get(p[t],b[0])]=true;
		}
	}
	dgs[b[0]].clear();
	while(q.size()){
		node t=q.front();q.pop_front();
		mp[get(t.p,t.pl)]=true;
//		cerr<<t.pl<<" "<<t.p<<" "<<t.dis<<"\n";
		if(t.pl==b[1]){
			cout<<t.dis;
			exit(0);
		}
		for(int j=0;j<dgs[t.pl].size();j++){
			int tt=dgs[t.pl][j];
			if(!mp[get(p[tt],t.pl)]){
				q.push_front({p[tt],t.pl,t.dis});
				mp[get(p[tt],t.pl)]=true;
			}
		}
		dgs[t.pl].clear();
		if(t.pl-t.p>=0){
			if(!mp[get(t.p,t.pl-t.p)]){
				q.push_back({t.p,t.pl-t.p,t.dis+1});
			}
		}
		if(t.pl+t.p<n){
			if(!mp[get(t.p,t.pl+t.p)]){
				q.push_back({t.p,t.pl+t.p,t.dis+1});
			}
		}
	}
	cout<<-1;
}

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>m;
	for(int i=0;i<m;i++){
		cin>>b[i]>>p[i];
		dgs[b[i]].push_back(i);
	}
	bfs();
	akioi;
}
