#include<bits/stdc++.h>
using namespace std;
template<const unsigned MAXN>
class blossom{
public:
	blossom():n_(0),cnt_(0),tim_(0){}
	void build(int n){n_=n;cnt_=0;tim_=0;for(int i=0;i<=n;++i){head_[i]=0;match_[i]=0;vis_[i]=0;}}
	void insert(int u,int v){add_edge(u,v);add_edge(v,u);}
	int solve(){for(int i=1;i<=n_;++i)match_[i]=0;int ans=0;for(int i=n_;i>=1;--i)if(!match_[i])ans+=match_root(i);return ans;}
	int get_match(int v)const{return match_[v];}
private:
	static constexpr int MAXM=(int)((size_t)MAXN*MAXN+MAXN+10);
	int n_,cnt_,tim_,qt_,head_[MAXN+1],nxt_[MAXM],go_[MAXM],match_[MAXN+1],pre_[MAXN+1],f_[MAXN+1],s_[MAXN+1],q_[MAXN+1],vis_[MAXN+1];
	blossom(const blossom&);
	blossom& operator=(const blossom&);
	void add_edge(int u,int v){go_[++cnt_]=v;nxt_[cnt_]=head_[u];head_[u]=cnt_;}
	int find(int x){return x==f_[x]?x:f_[x]=find(f_[x]);}
	int lca(int x,int y){for(++tim_,x=find(x),y=find(y);;x^=y^=x^=y)if(x){if(vis_[x]==tim_)return x;vis_[x]=tim_;x=find(pre_[match_[x]]);}}
	void shrink(int x,int y,int l){
		while(find(x)!=l){
			pre_[x]=y;if(s_[match_[x]]==1){s_[match_[x]]=0;q_[qt_++]=match_[x];}
			if(f_[x]==x)f_[x]=l;if(f_[match_[x]]==match_[x])f_[match_[x]]=l;y=match_[x];x=pre_[y];
		}
	}
	int match_root(int x){
		for(int i=1;i<=n_;++i)f_[i]=i;memset(s_,-1,sizeof(int)*(n_+1));int qh=0;qt_=0;q_[qt_++]=x;s_[x]=0;
		while(qh<qt_){
			int u=q_[qh++];
			for(int e=head_[u];e;e=nxt_[e]){
				int v=go_[e];
				if(s_[v]==-1){
					pre_[v]=u;s_[v]=1;
					if(!match_[v]){
						int uu=v,vv=u,lst;while(vv){lst=match_[vv];match_[vv]=uu;match_[uu]=vv;uu=lst;vv=pre_[uu];}return 1;
					}
					s_[match_[v]]=0;q_[qt_++]=match_[v];
				}else if(s_[v]==0&&find(v)!=find(u)){int l=lca(v,u);shrink(v,u,l);shrink(u,v,l);}
			}
		}
		return 0;
	}
};
int n,m;
blossom<1005>g;
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n>>m;g.build(n);
	for(int i=0;i<m;++i){
		int u,v;cin>>u>>v;
		g.insert(u,v);
	}
	int ans=g.solve();
	cout<<ans<<'\n';
	for(int i=1;i<=n;++i){
		int v=g.get_match(i);
		cout<<v<<' ';
	}
	return 0;
}
