#include "pre.h"
#include "05_DP/Min_Plus_Convex.cpp"
mt19937_64 rng(11);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
vector<ll> convex(int n, ll big){ vector<ll> d(max(n-1,0LL)); for(auto&x:d)x=R(-4,4)*big; sort(d.begin(),d.end()); vector<ll>a(n); if(n){a[0]=R(-5,5)*big; for(int i=1;i<n;i++)a[i]=a[i-1]+d[i-1];} return a;}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        int n=R(0,8),m=R(0,8); ll big= it%5==0 ? 100000000000000LL : 1;
        auto a=convex(n,big), b=convex(m,big);
        auto exp=Min_Plus_Convex::naive(a,b);
        if(Min_Plus_Convex::convex_convex(a,b)!=exp){printf("FAIL cc\n");return 1;}
        vector<ll> any(n); for(auto&x:any)x=R(0,3)==0?(ll)1e18:R(-5,5)*big;
        auto e2=Min_Plus_Convex::naive(any,b);
        auto g2=Min_Plus_Convex::convex_any(any,b);
        if(g2!=e2){printf("FAIL ca n=%lld m=%lld\n",n,m);for(ll x:any)printf("%lld ",x);puts("");for(ll x:b)printf("%lld ",x);puts("");for(ll x:e2)printf("%lld ",x);puts("");for(ll x:g2)printf("%lld ",x);puts("");return 1;}
        cases+=2;
    }
    printf("Min_Plus_Convex OK %lld cases\n",cases);
}
