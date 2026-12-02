#include<bits/stdc++.h>
#define int long long
#define cen cout << endl
#define c1 cout << 1 << " "
#define cs cout << " ";
using namespace std;
const int N=3e4+9;
int lg[N];
struct ST{
    int n;vector<int> ar;
    vector<vector<int>> f2;
    ST(int _n,int *st,int *ed):n(_n),ar(st,ed){}
    void init(int n) {
        f2.resize(n+1,vector<int>(22,0));
        memset(lg,0,sizeof(lg));
        for (int i=2;i<=n;i++)lg[i]=lg[i/2]+1;
        for (int i=1;i<=n;i++)f2[i][0]=ar[i-1];
        for (int i=1;i<=20;i++)for (int j=1;j<=n-(1<<i)+1;j++)f2[j][i]=min(f2[j][i-1],f2[j+(1<<(i-1))][i-1]);
    }
    int query(int l,int r) {
        if (l>r)swap(l,r);
        return min(f2[l][lg[r-l+1]],f2[r-(1<<lg[r-l+1])+1][lg[r-l+1]]);
    }
};
int sa1[N],rk1[N],last1[N],id1[N],cnt1[N],h1[N];//lcp
int sa2[N],rk2[N],last2[N],id2[N],cnt2[N],h2[N];//lcs
void get_sa(string str) {
    memset(cnt1,0,sizeof(cnt1));
    memset(cnt2,0,sizeof(cnt2));
    memset(last1,0,sizeof(last1));
    memset(last2,0,sizeof(last2));
    memset(rk1,0,sizeof(rk1));
    memset(rk2,0,sizeof(rk2));
    memset(sa1,0,sizeof(sa1));
    memset(sa2,0,sizeof(sa2));
    memset(h1,0,sizeof(h1));
    memset(h2,0,sizeof(h2));
    memset(id1,0,sizeof(id1));
    memset(id2,0,sizeof(id2));
    int n;n=str.size()-1;int p1=256,p2=256;
    for (int i=1;i<=n;i++)cnt1[rk1[i]=str[i]]++,cnt2[rk2[i]=str[n-i+1]]++;
    for (int i=1;i<=p1;i++)cnt1[i]+=cnt1[i-1],cnt2[i]+=cnt2[i-1];
    for (int i=n;i>=1;i--)sa1[cnt1[rk1[i]]--]=i,sa2[cnt2[rk2[i]]--]=i;
    for (int k=1;;k<<=1) {
        int temp1=0,temp2=0;
        for (int i=n-k+1;i<=n;i++)id1[++temp1]=i,id2[++temp2]=i;
        for (int i=1;i<=n;i++)if (sa1[i]>k)id1[++temp1]=sa1[i]-k;
        for (int i=1;i<=n;i++)if (sa2[i]>k)id2[++temp2]=sa2[i]-k;
        memset(cnt1,0,sizeof(cnt1)),memcpy(last1,rk1,sizeof(last1));
        memset(cnt2,0,sizeof(cnt2)),memcpy(last2,rk2,sizeof(last2));
        for (int i=1;i<=n;i++)cnt1[rk1[i]]++,cnt2[rk2[i]]++;
        for (int i=1;i<=max(p1,p2);i++)cnt1[i]+=cnt1[i-1],cnt2[i]+=cnt2[i-1];
        for (int i=n;i>=1;i--)sa1[cnt1[rk1[id1[i]]]--]=id1[i],sa2[cnt2[rk2[id2[i]]]--]=id2[i];
        p1=0,p2=0;
        for (int i=1;i<=n;i++)rk1[sa1[i]]=(last1[sa1[i]]==last1[sa1[i-1]]&&last1[sa1[i]+k]==last1[sa1[i-1]+k])?p1:++p1;
        for (int i=1;i<=n;i++)rk2[sa2[i]]=(last2[sa2[i]]==last2[sa2[i-1]]&&last2[sa2[i]+k]==last2[sa2[i-1]+k])?p2:++p2;
        if (p1==n&&p2==n)break;
    }
    for (int i=1,k=0;i<=n;i++) {
        if (rk1[i]==1)continue;if (k)k--;
        while (str[i+k]==str[sa1[rk1[i]-1]+k])k++;
        h1[rk1[i]]=k;
    }
    reverse(str.begin()+1,str.end());
    for (int i=1,k=0;i<=n;i++) {
        if (rk2[i]==1)continue;if (k)k--;
        while (str[i+k]==str[sa2[rk2[i]-1]+k])k++;
        h2[rk2[i]]=k;
    }
}
int ar[N],br[N];
int get(ST &now,int x,int y,int op) {//1 lcp 2 lcs
    if (op==1)return now.query(min(rk1[x],rk1[y])+1,max(rk1[x],rk1[y]));
    if (op==2)return now.query(min(rk2[x],rk2[y])+1,max(rk2[x],rk2[y]));
}
void f() {
    memset(ar,0,sizeof(ar));
    memset(br,0,sizeof(br));
    vector<int> pos;
    int n;string str;cin >> str;n=str.size();str=" "+str;
    get_sa(str);
    ST lcp(n,h1+1,h1+1+n),lcs(n,h2+1,h2+1+n);
    lcp.init(n),lcs.init(n);
    for (int len=1;len<=n/2;len++) {
        pos.clear();
        for (int i=1;i<=n;i+=len)pos.push_back(i);
        for (int i=1;i<pos.size();i++) {
            int a=get(lcp,pos[i-1],pos[i],1),b=get(lcs,n-pos[i-1]+2,n-pos[i]+2,2);
            if (a+b<len)continue;
            a=min(len,a),b=min(b,len-1);
            int meg=a+b-len;
            ar[pos[i]+a-meg-1]++,ar[pos[i]+a]--;
            br[pos[i-1]-b]++,br[pos[i-1]-b+meg+1]--;
        }
    }
    for (int i=1;i<=n;i++)ar[i]+=ar[i-1],br[i]+=br[i-1];
    int ans=0;
    for (int i=1;i<n;i++)ans+=ar[i]*br[i+1];
    cout << ans;
}
signed main() {
    // f();
    int t;cin >> t;
    while (t--) {
        f();
        cen;
    }
    return 0;
}
