#include<bits/stdc++.h>
using namespace std;
//#define int long long
const int inf=1e9,mod=998244353,maxn=3e4;
vector<int>dx={-1,1,0,0,-1,-1,1,1},dy={0,0,-1,1,-1,1,-1,1};
vector<int>fac(maxn+1,1),inv_fac(maxn+1,1);
int ksm(int a,int b)
{
    if(b==0) return 1;
    if(b==1) return a;
    int ans=ksm(a,b/2);
    ans=ans*ans%mod;
    if(b&1) ans=ans*a%mod;
    return ans;
}
void init()
{
    for(int i=1;i<=maxn;++i) fac[i]=fac[i-1]*i%mod;
    inv_fac[maxn]=ksm(fac[maxn],mod-2);
    for(int i=maxn-1;i>=0;--i) inv_fac[i]=inv_fac[i+1]*(i+1)%mod;
}
int C(int n,int m)
{
    return fac[n]*inv_fac[m]%mod*inv_fac[n-m]%mod;
}
struct node
{
    int pos,ab,cost;
};
bitset<maxn+1>mp[maxn+1];
void solve()
{
    int n,m;cin>>n>>m;
    int spos,sab;cin>>spos>>sab;
    int epos,eab;cin>>epos>>eab;
    vector<vector<int>>g(n+1);
    int blen=max(1,(int)sqrt(n));
    vector<bool>dp(n*blen+blen+10);
    for(int i=1;i<=m-2;++i)
    {
        int pos,ab;cin>>pos>>ab;
        g[pos].push_back(ab);
    }    
    deque<node>dq;
    dq.push_back({spos,sab,0});
    if(sab>blen) mp[spos].set(sab);
    else dp[spos*blen+sab+1]=1;
    for(auto val:g[spos]) 
    {
        dq.push_back({spos,val,0});
        if(val>blen) mp[spos].set(val);
        else dp[spos*blen+val+1]=1;
    }
    g[spos].clear();
    //检查这个状态是否已经到达
    auto check=[&](int pos,int ab)->bool
    {
        if((ab>blen&&mp[pos][ab])||(ab<=blen&&dp[pos*blen+ab+1]!=0)) return true;
        return false;
    };
    while(!dq.empty())
    {
        auto [pos,ab,cost]=dq.front();dq.pop_front();
        if(pos==epos)
        {
            cout<<cost<<endl;
            return;
        }
        // if(check(pos,ab)) continue;
        // cout<<"NOW pos "<<pos<<' '<<ab<<' '<<cost<<endl;
        if(pos+ab<n&&(!check(pos+ab,ab)))
        {
            dq.push_back({pos+ab,ab,cost+1});
            if(ab>blen) mp[pos+ab].set(ab);
            else dp[(pos+ab)*blen+ab+1]=1;
            for(auto val:g[pos+ab])
            {
                if(check(pos+ab,val)) continue;
                if(val>blen) mp[pos+ab].set(val);
                else dp[(pos+ab)*blen+val+1]=1;
                dq.push_back({pos+ab,val,cost+1});
            }
            g[pos+ab].clear();
        }
        if(pos-ab>=0&&(!check(pos-ab,ab)))
        {
            dq.push_back({pos-ab,ab,cost+1});
            if(ab>blen) mp[pos-ab].set(ab);
            else dp[(pos-ab)*blen+ab+1]=1;
            for(auto val:g[pos-ab])
            {
                if(check(pos-ab,val)) continue;
                if(val>blen) mp[pos-ab].set(val);
                else dp[(pos-ab)*blen+val+1]=1;
                dq.push_back({pos-ab,val,cost+1});
            } 
            g[pos-ab].clear();
        }
    }
    cout<<-1<<endl;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t=1;
   // init();
   // cin>>t;
    while(t--)
        solve();
    //system("pause");
    return 0;
}
