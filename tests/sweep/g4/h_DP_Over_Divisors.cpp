#include "pre.h"
#include "05_DP/DP_Over_Divisors.cpp"
mt19937_64 rng(5);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<3000;it++){
        ll N=R(0,30); ll mod=R(0,2)==0?0:(R(0,1)?998244353:R(1,3));
        DP_Over_Divisors D(N,mod);
        auto red=[&](ll x){return mod? ((x%mod)+mod)%mod : x;};
        vector<ll>f(N+1),g(N+1); for(auto&x:f)x=R(-5,5); for(auto&x:g)x=R(-5,5);
        if(mod){for(auto&x:f)x=red(x);for(auto&x:g)x=red(x);}
        f[0]=777; g[0]=777;
        vector<ll> dz(N+1,0),mz(N+1,0),gc(N+1,0),lc(N+1,0);
        dz[0]=mz[0]=777;
        for(ll n=1;n<=N;n++)for(ll d=1;d<=N;d++){ if(n%d==0)dz[n]=red(dz[n]+f[d]); if(d%n==0)mz[n]=red(mz[n]+f[d]);}
        for(ll i=1;i<=N;i++)for(ll j=1;j<=N;j++){ll gg=__gcd(i,j),l=i/gg*j; gc[gg]=red(gc[gg]+f[i]*g[j]); if(l<=N)lc[l]=red(lc[l]+f[i]*g[j]);}
        auto a=f; D.divisor_zeta(a); if(a!=dz){puts("FAIL dz");return 1;}
        D.divisor_mobius(a); if(a!=f){puts("FAIL dm");return 1;}
        a=f; D.multiple_zeta(a); if(a!=mz){puts("FAIL mz");return 1;}
        D.multiple_mobius(a); if(a!=f){puts("FAIL mm");return 1;}
        auto h=D.gcd_convolution(f,g); h[0]=0; gc[0]=0; if(h!=gc){printf("FAIL gcd N=%lld mod=%lld\n",N,mod);return 1;}
        h=D.lcm_convolution(f,g); h[0]=0; lc[0]=0; if(h!=lc){puts("FAIL lcm");return 1;}
        cases++;
    }
    printf("DP_Over_Divisors OK %lld cases\n",cases);
}
