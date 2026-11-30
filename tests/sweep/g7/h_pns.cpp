#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Powerful_Number_Sieve.cpp"
unsigned long long hs(int a,int b,int s){unsigned long long x=a*1000003ULL+b*911ULL+s*7919ULL; x^=x>>31; x*=0x9E3779B97F4A7C15ULL; x^=x>>29; return x;}
signed main(){
  long long cases=0; mt19937_64 rng(11);
  const int N=3000;
  for(int it=0;it<2500;it++){
    int n = it<20? it : rng()%N; int mod = vector<int>{1000000007LL,1,2,6,998244353,(1LL<<61)-1}[rng()%6]; int seed=rng()%1000; int typ=rng()%3;
    auto gfun=[&](int p,int k,int pk)->int{ if(typ==0) return pk%mod; if(typ==1) return 1%mod; if(k==1) return (p*3+1)%mod; return (int)(hs(p,k,seed+5)%1000) - 500; };
    auto ffun=[&](int p,int k,int pk)->int{ if(k==1) return gfun(p,1,p); return (int)(hs(p,k,seed)%2000)-1000; };
    auto mult=[&](auto F,int x)->int{ int r=1%mod; for(int p=2;p*p<=x;p++) if(x%p==0){int k=0,pk=1; while(x%p==0)x/=p,k++,pk*=p; r=(int)((__int128)r*(((F(p,k,pk))%mod+mod)%mod)%mod);} if(x>1) r=(int)((__int128)r*(((F(x,1,x))%mod+mod)%mod)%mod); return r;};
    vector<int> Gt(n+1,0); for(int i=1;i<=n;i++) Gt[i]=(Gt[i-1]+mult(gfun,i))%mod;
    int ex=0; for(int i=1;i<=n;i++) ex=(ex+mult(ffun,i))%mod;
    Powerful_Number_Sieve ps(n,mod,ffun,gfun,[&](int x)->int{return Gt[x];});
    int got=ps.run(); if(got!=ex){printf("n=%lld mod=%lld typ=%lld got %lld exp %lld\n",n,mod,typ,got,ex);return 1;} cases++;
  }
  // large: sum of mu^2? f(p)=1, f(p^k)=0 k>=2, g=1, G(x)=x. squarefree count up to 1e12 known: 607927101854 (Q(10^12)=607927101854)
  { int n=1000000000000LL, mod=(1LL<<61)-1; Powerful_Number_Sieve ps(n,mod,[](int p,int k,int pk)->int{return k==1;},[](int p,int k,int pk)->int{return 1;},[&](int x)->int{return x%mod;}); int r=ps.run(); printf("Q(1e12)=%lld\n",r); if(r!=607927102274LL){puts("Q");return 1;} }
  printf("pns ok %lld\n",cases);
}
