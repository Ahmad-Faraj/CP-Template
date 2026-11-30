#include "pre.h"
#include "05_DP/Subset_Convolution.cpp"
mt19937_64 rng(15);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<2000;it++){
        int B=R(0,9); ll n=1LL<<B; ll mod= it%3==0 ? 998244353 : (it%3==1 ? R(1,7) : 1073741789);
        Subset_Convolution sc(mod);
        vector<ll> f(n),g(n); for(auto&x:f)x= it%5==0 ? R(-4e18,4e18) : R(-5,5); for(auto&x:g)x= it%5==0? R(-4e18,4e18): R(-5,5);
        if(it%17==0) for(auto&x:f) x=mod-1;
        vector<ll> h(n,0);
        auto rd=[&](ll x){return (x%mod+mod)%mod;};
        for(ll S=0;S<n;S++) for(ll A=S;;A=(A-1)&S){ h[S]=(h[S]+(__int128)rd(f[A])*rd(g[S^A]))%mod; if(!A)break; }
        if(sc.convolve(f,g)!=h){printf("FAIL B=%lld mod=%lld\n",B,mod);return 1;}
        cases++;
    }
    printf("Subset_Convolution OK %lld cases\n",cases);
}
