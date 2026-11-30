#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Du_Sieve.cpp"
mt19937_64 rng(8);
signed main(){ long long cases=0,fails=0; const ll N=20000000;
    vector<int32_t> phi(N+1), mu(N+1,1); iota(phi.begin(),phi.end(),0); vector<char> comp(N+1,0); mu[0]=0;
    for(ll i=2;i<=N;i++) if(phi[i]==i) for(ll j=i;j<=N;j+=i) phi[j]-=phi[j]/i;
    for(ll i=2;i<=N;i++) if(!comp[i]){ for(ll j=i;j<=N;j+=i) comp[j]=1,mu[j]=-mu[j]; for(ll j=i*i;j<=N;j+=i*i) mu[j]=0; }
    vector<ll> P(N+1,0), M(N+1,0); for(ll i=1;i<=N;i++) P[i]=P[i-1]+phi[i], M[i]=M[i-1]+mu[i];
    auto chk=[&](ll got,ll want,const char*w,ll n,ll mod){ cases++; if(got!=want){fails++; if(fails<15) printf("%s n=%lld mod=%lld got %lld want %lld\n",w,n,mod,got,want);} };
    vector<ll> mods={0,1,2,3,1000000007,998244353,7};
    for(ll n=0;n<=3000;n++) for(ll mod:mods){ ll wp= mod? P[n]%mod:P[n], wm= mod? ((M[n]%mod)+mod)%mod : M[n];
        chk(Du_Sieve::phi_sum(n,mod),wp,"phi",n,mod); chk(Du_Sieve::mu_sum(n,mod),wm,"mu",n,mod); }
    for(int it=0;it<300;it++){ ll n=rng()%N+1; if(it<20) n=N-it; ll mod=mods[rng()%mods.size()];
        ll wp= mod? P[n]%mod:P[n], wm= mod? ((M[n]%mod)+mod)%mod : M[n];
        chk(Du_Sieve::phi_sum(n,mod),wp,"phiR",n,mod); chk(Du_Sieve::mu_sum(n,mod),wm,"muR",n,mod); }
    // generic constructor, various L, get at n/i
    for(int it=0;it<300;it++){ ll n=rng()%1000000+1; ll L=rng()%200; if(it%5==0) L=0; if(it%7==0) L=n+5; ll mod=mods[rng()%mods.size()];
        vector<ll> small(L+1); for(ll i=0;i<=L;i++) small[i]= i<=N? M[i]:0;
        Du_Sieve d(n,small,[&](ll x){return mod? x%mod:x;},[&](ll x)->ll{return x>=1;},mod);
        for(ll i=1;i<=n;i=i*3+1){ ll x=n/i; ll w= mod? ((M[x]%mod)+mod)%mod : M[x]; chk(d.get(x),w,"gen",x,mod); } }
    printf("Du cases=%lld fails=%lld\n",cases,fails); }
