#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Linear_Sieve.cpp"
signed main(){ long long cases=0,fails=0;
    for(int N: {1,2,3,10,97,1000,30000}){ Linear_Sieve s(N);
        vector<ll> pr; for(ll i=2;i<=N;i++){ bool p=true; for(ll d=2;d*d<=i;d++) if(i%d==0) p=false; if(p) pr.push_back(i);} cases++; if(vector<ll>(s.primes.begin(),s.primes.end())!=pr) fails++;
        auto dc=s.divisor_count(), ds=s.divisor_sum(); auto f=s.multiplicative([](ll p,ll e,ll pe){ return pe*p; },1000000007); // f(p^e)=p^(e+1)
        for(ll i=1;i<=N;i++){ ll x=i, sp=0, ph=i, mu=1, d=0, sg=0; for(ll q=2;q*q<=x;q++) if(x%q==0){ if(!sp) sp=q; int e=0; while(x%q==0) x/=q,e++; ph=ph/q*(q-1); if(e>1) mu=0; else mu=-mu; } if(x>1){ if(!sp) sp=x; ph=ph/x*(x-1); mu=-mu; }
            if(i==1) sp=1; for(ll t=1;t<=i;t++) if(i%t==0) d++,sg+=t; 
            ll fw=1; { ll y=i; for(ll q=2;q*q<=y;q++) if(y%q==0){ ll pe=1; while(y%q==0) y/=q,pe*=q; fw=fw*(pe*q%1000000007)%1000000007; } if(y>1) fw=fw*(y*y%1000000007)%1000000007; }
            cases++; if(s.spf[i]!=sp||s.phi[i]!=ph||s.mu[i]!=mu||dc[i]!=d||ds[i]!=sg||f[i]!=fw||s.is_prime(i)!=(sp==i&&i>1)){ fails++; if(fails<10) printf("N=%d i=%lld\n",N,i);} 
            auto fz=s.factorize(i); ll prod=1; for(auto [p,e]:fz){ for(int j=0;j<e;j++) prod*=p; } if(prod!=i) fails++; }
        if(s.is_prime(0)||s.is_prime(N+1)) fails++; }
    Linear_Sieve big(10000000); cases++; if(big.primes.size()!=664579) fails++;
    printf("LS cases=%lld fails=%lld\n",cases,fails); }
