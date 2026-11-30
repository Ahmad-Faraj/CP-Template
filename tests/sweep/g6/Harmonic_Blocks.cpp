#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Harmonic_Blocks.cpp"
mt19937_64 rng(15);
signed main(){ long long cases=0,fails=0; vector<ll> mods={1000000007,998244353,7,(ll)4e18};
    for(ll n=0;n<=3000;n++){ ll sf=0; for(ll i=1;i<=n;i++) sf+=n/i; cases++; if(sum_floor(n)!=sf) fails++;
        // blocks cover 1..n exactly with constant q
        ll exp=1; bool ok=true; for_each_block(n,[&](ll l,ll r,ll q){ if(l!=exp||r<l||r>n) ok=false; for(ll i=l;i<=r;i++) if(n/i!=q) ok=false; exp=r+1; }); if(exp!=n+1) ok=false; cases++; if(!ok) fails++;
        for(ll md:mods){ __int128 sm=0,ss=0; for(ll i=1;i<=n;i++) sm+=n%i, ss+=(__int128)i*(n/i); cases+=2; if(sum_mod_i(n,md)!=(ll)(sm%md)) fails++; if(sum_sigma(n,md)!=(ll)(ss%md)) fails++; } }
    for(int it=0;it<3000;it++){ ll n=rng()%300+1, m=rng()%300+1; ll exp=1; bool ok=true; for_each_block2(n,m,[&](ll l,ll r,ll qn,ll qm){ if(l!=exp||r<l) ok=false; for(ll i=l;i<=r;i++) if(n/i!=qn||m/i!=qm) ok=false; exp=r+1; }); if(exp!=min(n,m)+1) ok=false; cases++; if(!ok) fails++; }
    // big n: number of blocks ~ 2 sqrt n, walk terminates
    ll n=(ll)1e18, cnt=0; for_each_block(n,[&](ll,ll,ll){cnt++;}); cases++; if(cnt>2000000001LL||cnt<1999999990LL) {fails++; printf("cnt %lld\n",cnt);} 
    ll n2=(ll)1e12; ll s=sum_sigma(n2,1000000007); ll t=sum_mod_i(n2,1000000007); cases++; if(((__int128)n2%1000000007*(n2%1000000007)%1000000007 - s - t)%1000000007!=0) fails++;
    printf("HB cases=%lld fails=%lld\n",cases,fails); }
