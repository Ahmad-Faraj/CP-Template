#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Inclusion_Exclusion.cpp"
mt19937_64 rng(16);
signed main(){ long long cases=0,fails=0;
    for(ll m=1;m<=400;m++) for(ll n=-1;n<=200;n+=1+(n>50)*7){ ll w=0; for(ll x=1;x<=n;x++) w+=__gcd(x,m)==1; cases++; if(count_coprime(n,m)!=w){fails++; if(fails<5) printf("cc n=%lld m=%lld\n",n,m);} }
    for(int it=0;it<300;it++){ ll m=rng()%1000000000000LL+1; if(it%3==0) m=614889782588491410LL/(1+rng()%3==0?1:1); ll n=rng()%5000; ll w=0; if(m>1000000000000LL) { /* product of first 15 primes: check vs brute small n */ } for(ll x=1;x<=n;x++) w+=__gcd(x,m)==1; cases++; if(count_coprime(n,m)!=w) fails++; }
    // pie: count numbers in [1,N] divisible by none of a list
    for(int it=0;it<3000;it++){ int k=rng()%6; vector<ll> a(k); for(auto&x:a) x=rng()%12+1; ll N=rng()%200;
        auto f=[&](ll mask){ ll l=1; for(int i=0;i<k;i++) if(mask>>i&1){ l=l/__gcd(l,a[i])*a[i]; } return N/l; };
        ll none=0,any=0; for(ll x=1;x<=N;x++){ bool d=false; for(ll v:a) if(x%v==0) d=true; none+=!d; any+=d; }
        cases+=2; if(pie_none(k,f)!=none) fails++; if(pie_any(k,f)!=any) fails++; }
    // Gcd_Pairs
    Gcd_Pairs gp(300);
    for(int it=0;it<3000;it++){ ll A=rng()%60, B=rng()%60, d=rng()%10+1; if(it%10==0) d=rng()%100+1; ll w=0; for(ll x=1;x<=A;x++) for(ll y=1;y<=B;y++) w+=__gcd(x,y)==d; cases++; if(gp.count(A,B,d)!=w){fails++; if(fails<10) printf("gp A=%lld B=%lld d=%lld\n",A,B,d);} }
    Gcd_Pairs g1(1); cases++; if(g1.count(1,1,1)!=1) fails++;
    for(int it=0;it<2000;it++){ int n=rng()%10; ll V=rng()%20+1; vector<ll> a(n); for(auto&x:a) x=rng()%(V+1); auto e=exact_gcd_pairs(a,V);
        vector<ll> w(V+1,0); for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(a[i]>0&&a[j]>0) w[__gcd(a[i],a[j])]++; cases++; if(e!=w){ fails++; if(fails<10) printf("egp n=%d V=%lld\n",n,V);} }
    printf("IE cases=%lld fails=%lld\n",cases,fails); }
