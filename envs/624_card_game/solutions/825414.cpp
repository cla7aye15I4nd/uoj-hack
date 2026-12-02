#include <bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;

struct awa
{
    int val,idx,isa;
    awa()=default;
    awa(int val,int idx,int isa)
        :val(val),idx(idx),isa(isa){}

    bool operator<(const awa& x) const
    {
        if(val!=x.val) return val<x.val;
        return isa;
    }
};


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);


    int n,m;
    cin>>n>>m;

    vector<awa> a(n<<1);
    for(int i=0;i<n;++i)
    {
        cin>>a[i].val;
        a[i].idx=i;
        a[i].isa=1;
    }
    for(int i=0;i<n;++i)
    {
        cin>>a[i+n].val;
        a[i+n].idx=i;
        a[i+n].isa=2;
    }

    sort(a.begin(),a.end());

    int cnt=0;
    int cntb=0;
    vector<int> vis(n);
    int r=-1;
    int res=INT_MAX;
    for(int l=0;l<n<<1;++l)
    {
        if(l)
        {
            auto& [val,idx,isa]=a[l-1];
            if(isa==1)
            {
                if(vis[idx]==1)
                {
                    --cnt;
                }
                else
                {
                    ++cntb;
                }
            }
            else
            {
                if(vis[idx]==2)
                {
                    --cnt;
                    --cntb;
                }
            }
            vis[idx]^=isa;
        } // del l-1

        while(cnt<n||cntb>m)
        {
            ++r;
            if(r==n<<1)
            {
                cout<<res;
                return 0;
            }

            auto& [val,idx,isa]=a[r];
            if(isa==1)
            {
                if(vis[idx]==0)
                {
                    ++cnt;
                }
                else
                {
                    --cntb;
                }
            }
            else
            {
                if(vis[idx]==0)
                {
                    ++cnt;
                    ++cntb;
                }
            }
            vis[idx]^=isa;
        }
        res=min(res,a[r].val-a[l].val);
    }
    cout<<res;
}
