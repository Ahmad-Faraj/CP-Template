#include "pre.h"
#include "05_DP/Product_At_Least_K.cpp"
mt19937_64 rng(13);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<5000;it++){
        int n=R(0,10); vector<ll>a(n); for(auto&x:a)x=R(0,2)==0?1:R(1,7); if(it%50==0)for(auto&x:a)x=R(1,1000000000000LL);
        ll M=R(-2,60); if(it%7==0) M=R(0,2000); if(it%50==0) M=R(1,10000000000000LL);
        ll mod=R(0,3)==0?R(1,4):1000000007;
        ll am=0,al=0;
        for(int m=0;m<(1<<n);m++){ __int128 p=1; for(int i=0;i<n;i++) if(m>>i&1){p*=a[i]; if(p>(__int128)4e18)p=(__int128)4e18;} if(p<=M)am++; if(p>=M)al++; }
        ll g1=Product_At_Least_K::at_most(a,M,mod), g2=Product_At_Least_K::at_least(a,M,mod);
        if(g1!=am%mod||g2!=al%mod){printf("FAIL n=%lld M=%lld got %lld %lld exp %lld %lld\n",n,M,g1,g2,am,al);return 1;}
        cases++;
    }
    printf("Product_At_Least_K OK %lld cases\n",cases);
}
