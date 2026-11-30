#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Lagrange_Interpolation.cpp"
mt19937_64 rng(18);
ll pw(ll b,ll e,ll p){ ll r=1%p; b=((b%p)+p)%p; for(;e;e>>=1,b=(__int128)b*b%p) if(e&1) r=(__int128)r*b%p; return r; }
signed main(){ long long cases=0,fails=0; vector<ll> ps={1000000007,998244353,13,101};
    auto chk=[&](ll g,ll w,const char*s,ll p,ll a){ cases++; if(g!=w){fails++; if(fails<15) printf("%s p=%lld a=%lld got %lld want %lld\n",s,p,a,g,w);} };
    for(int it=0;it<20000;it++){ ll p=ps[rng()%ps.size()]; Lagrange_Interpolation L(p); int d=rng()%8; if(d+2>p) d=p-2; vector<ll> c(d+1); for(auto&x:c) x=(ll)(rng()%21)-10;
        auto P=[&](ll x){ ll v=0; ll xm=((x%p)+p)%p; for(int j=d;j>=0;j--) v=(((__int128)v*xm+c[j])%p+p)%p; return v; };
        vector<ll> y(d+1); for(int i=0;i<=d;i++) y[i]=P(i); if(it%5==0) for(auto&v:y) v-=p*3; // unnormalized
        ll x=(ll)(rng()%30)-10; if(it%3==0) x=(ll)rng(); 
        chk(L.eval_consecutive(y,x),P(x),"cons",p,x);
        // arbitrary distinct points
        set<ll> used; vector<ll> xs,ys; while((int)xs.size()<=d){ ll t=(ll)(rng()%(2*p))-p; if(it%4==0) t=(ll)(rng()%2000000000000LL)-1000000000000LL; ll tm=((t%p)+p)%p; if(used.count(tm)) continue; used.insert(tm); xs.push_back(t); ys.push_back(P(t)); }
        chk(L.eval(xs,ys,x),P(x),"eval",p,x); chk(L.eval(xs,ys,xs[0]),P(xs[0]),"evalpt",p,x);
        if(p>20){ ll n=rng()%50+ (it%2? 0 : (ll)(rng()>>3)); int k=rng()%6; ll w=0; if(n<=200){ for(ll i=1;i<=n;i++) w=(w+pw(i,k,p))%p; chk(L.power_sum(n,k),w,"psum",p,n);} }
    }
    Lagrange_Interpolation L; chk(L.eval_consecutive({},5),0,"empty",0,0); chk(L.eval_consecutive({7},123),7,"n0",0,0); chk(L.power_sum(0,3),0,"ps0",0,0);
    chk(L.power_sum(1000000000000000000LL,1), (ll)((__int128)(1000000000000000000LL%1000000007)*((1000000000000000001LL)%1000000007)%1000000007*500000004%1000000007),"psbig",0,0);
    printf("LI cases=%lld fails=%lld\n",cases,fails); }
