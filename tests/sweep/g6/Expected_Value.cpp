#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Expected_Value.cpp"
mt19937_64 rng(9);
signed main(){ long long cases=0,fails=0; vector<ll> ps={2,3,5,7,13,1000000007,998244353,(1LL<<61)-1};
    auto chk=[&](ll g,ll w,const char*s,ll p,ll a,ll b){ cases++; if(g!=w){fails++; if(fails<15) printf("%s p=%lld a=%lld b=%lld got %lld want %lld\n",s,p,a,b,g,w);} };
    for(int it=0;it<20000;it++){ ll p=ps[rng()%ps.size()]; Expected_Value E(p); auto nm=[&](ll x){return ((x%p)+p)%p;};
        ll r=(ll)(rng()%7)-3; if(it%3==0) r=(ll)rng(); if(it%5==0) r=1; if(it%6==0) r=0; if(it%11==0) r=p+1;
        ll n=rng()%30; if(it%10==0) n=0;
        ll s=0,c=1%p; for(ll i=0;i<n;i++){ s=(s+c)%p; c=(__int128)c*nm(r)%p; } chk(E.geo_sum(r,n),s,"geo",p,r,n);
        ll q=(ll)rng(); if(nm(q)==0) q=1; ll a=(ll)rng();
        ll f=E.frac(a,q); chk((__int128)f*nm(q)%p,nm(a),"frac",p,a,q);
        ll pw=1%p; ll e=rng()%50; for(ll i=0;i<e;i++) pw=(__int128)pw*nm(a)%p; chk(E.power(a,e),pw,"pow",p,a,e);
        chk(E.mul(a,q),(ll)((__int128)nm(a)*nm(q)%p),"mul",p,a,q);
        if(nm(r)!=1){ ll gi=E.geo_inf(r); chk((__int128)gi*nm(1-nm(r))%p,1%p,"geoinf",p,r,0);} 
        chk((__int128)E.tries(q)*nm(q)%p,1%p,"tries",p,q,0);
        if(p>30){ ll m=rng()%25; ll h=0; for(ll i=1;i<=m;i++) h=(h+E.inv(i))%p; chk(E.coupon(m),(__int128)h*m%p,"coupon",p,m,0);} 
    }
    Expected_Value E; chk(E.coupon(0),0,"c0",0,0,0); chk(E.coupon(1),1,"c1",0,0,0); chk(E.coupon(2),3,"c2",0,0,0);
    chk(E.geo_sum(1,1000000000000000000LL),1000000000000000000LL%1000000007,"geo1",0,0,0);
    printf("EV cases=%lld fails=%lld\n",cases,fails); }
