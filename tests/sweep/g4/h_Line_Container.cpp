#include "pre.h"
#include "05_DP/Line_Container.cpp"
mt19937_64 rng(9);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
signed main(){
    int cases=0;
    for(int it=0;it<4000;it++){
        bool mx=R(0,1); Line_Container h(mx); vector<pair<ll,ll>> L;
        ll C = it%4==0 ? 1000000000LL : 5;
        ll X = it%4==0 ? 1000000000LL : 6;
        if(!h.empty()){puts("FAIL empty");return 1;}
        for(int op=0;op<25;op++){
            if(L.empty()||R(0,1)){ll k=R(-C,C),m=R(-C,C); if(it%4==0) m=R(-1000000000000000000LL/2,1000000000000000000LL/2); h.add(k,m);L.push_back({k,m});}
            else{ ll x=R(-X,X); __int128 best=mx?LLONG_MIN:LLONG_MAX; for(auto [k,m]:L){__int128 v=(__int128)k*x+m; best=mx?max(best,v):min(best,v);}
                if(best>LLONG_MAX||best<LLONG_MIN) continue;
                ll got=h.query(x); if(got!=(ll)best){printf("FAIL mx=%lld x=%lld got %lld\n",mx,x,got);return 1;} cases++;}
        }
    }
    printf("Line_Container OK %lld queries\n",cases);
}
