#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,r,l) for(int i=(r);i>=(l);--i)
const int NR=3e4+5,P=1e9+7;
int T,n,Da[NR],Db[NR];
string S;
ll hs[NR],pw[NR];
ll val(int L,int R) {
    return (hs[R]-hs[L-1]*pw[R-L+1]%P+P)%P;
} 
void work() {
    cin>>S;
    n=S.size();
    S=' '+S;
    pw[0]=1;
    rep(i,0,n)Da[i]=Db[i]=0;
    hs[0]=1;
    rep(i,1,n) {
        pw[i]=pw[i-1]*37%P;
        hs[i]=(hs[i-1]*37+(S[i]-'a'+1))%P;
    }
    rep(L,2,n/2) {
        for(int p=1;p<=n;p+=L) {
            int q=p+L;
            if(q<=n) {
                int l=1,r=min(p,q-p);
                if(S[p]^S[q])l=r=0;
                else
                while(l<r) {
                    int mid=(l+r+1)>>1;
                    if(val(p-mid+1,p)==val(q-mid+1,q)) l=mid;
                    else r=mid-1;
                } 
                int H_0=q-r+1;
                l=1,r=min(n-q,q-p-1);
                if(q==n||(S[p+1]^S[q+1]))l=r=0;
                else
                while(l<r) {
                    int mid=(l+r+1)>>1;
                    if(val(p+1,p+mid)==val(q+1,q+mid)) l=mid;
                    else r=mid-1;
                } 
                int H_1=(p+1)+r;
                if(H_0>H_1)continue;
                ++Db[p-(q-H_0+1)+1],--Db[p-(q-H_1+1)+2];
                ++Da[p-(q-H_0+1)+1+(L<<1)-1],--Da[p-(q-H_1+1)+2+(L<<1)-1];
            }
        }
    }
    rep(i,1,n) Da[i]+=Da[i-1],Db[i]+=Db[i-1];
    rep(i,1,n-1) {
        if(S[i]==S[i+1])
            ++Da[i+1],++Db[i];
    }
    long long ans=0;
    rep(i,1,n-1) {
        ans+=1ll*Da[i]*Db[i+1];
    }
    cout<<ans<<'\n';
}
int main() {
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>T;
    while(T--)
        work();
    return 0;
}
