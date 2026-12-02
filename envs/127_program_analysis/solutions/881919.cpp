
#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=100100;
int n,T,c[N*2],tot=0,fa[N*2];
struct S{int x,y,z;}a[N];
int find(int x)
{
    if(fa[x]!=x) fa[x]=find(fa[x]);
    return fa[x];
}
int main()
{
    scanf("%d",&T);
    while(T--){
        int i,size;
        bool f=true;
        scanf("%d",&n);
        tot=0; memset(c,0,sizeof(c));
        for(i=1;i<=2*n;++i) fa[i]=i;
        for(i=1;i<=n;++i){
            scanf("%d%d%d",&a[i].x,&a[i].y,&a[i].z);
            c[++tot]=a[i].x;
            c[++tot]=a[i].y;
        }
        sort(c+1,c+tot+1);
        size=unique(c+1,c+tot+1)-c-1;   
        for(i=1;i<=n;++i){
            tot=a[i].x;
            a[i].x=upper_bound(c+1,c+size+1,a[i].x)-c-1;
            tot=a[i].y;
            a[i].y=upper_bound(c+1,c+size+1,a[i].y)-c-1;
        }
        for(i=1;i<=n;++i)
          if(a[i].z){
            int r1=find(a[i].x),r2=find(a[i].y);
            if(r1!=r2) fa[r1]=r2;
          }
        for(i=1;i<=n;++i)
          if(!a[i].z)
            if(find(a[i].x)==find(a[i].y)){
                f=false;
                break;
            }
        if(f) printf("YES\n");
        else printf("NO\n");
    }
}
