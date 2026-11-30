#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Tonelli_Shanks.cpp"
signed main(){
  long long cases=0;
  vector<int> ps; for(int p=2;p<=3000;p++){bool ok=true; for(int d=2;d*d<=p;d++) if(p%d==0) ok=false; if(ok) ps.push_back(p);}
  ps.push_back(998244353); ps.push_back(1000000007); ps.push_back(469762049);
  for(int p:ps){ vector<char> isr(p<=3000?p:0,0); if(p<=3000) for(int x=0;x<p;x++) isr[x*x%p]=1;
    int lim = p<=3000? p : 3000;
    for(int a=-lim;a<2*lim;a++){ int am=((a%p)+p)%p; int r=sqrt_mod(a,p); bool qr=is_quadratic_residue(a,p);
      if(r>=0){ if(r>=p || (__int128)r*r%p!=am){printf("bad root a=%lld p=%lld\n",a,p);return 1;} if(!qr){puts("qr mismatch");return 1;} }
      else { if(qr){puts("qr mismatch2");return 1;} if(p<=3000 && isr[am]){printf("missed a=%lld p=%lld\n",a,p);return 1;} }
      cases++; } }
  // big primes near 9e18 incl p = 1 mod 2^k
  vector<int> big={9223372036854775783LL, 4611686018427387847LL, 2305843009213693951LL, 1000000000000000003LL, 999999999999999989LL};
  // find big primes = 1 mod 2^20 via MR
  auto mulm=[](int a,int b,int m){return (int)((__int128)a*b%m);};
  auto isprime=[&](int n){ if(n<2) return false; for(int p:{2,3,5,7,11,13,17,19,23,29,31,37}) if(n%p==0) return n==p; int d=n-1,s=0; while(!(d&1)) d>>=1,s++; for(int a:{2,325,9375,28178,450775,9780504,1795265022}){ int x=sqrt_mod_pow(a%n,d,n); if(x==0||x==1||x==n-1) continue; bool c=true; for(int i=1;i<s&&c;i++){x=mulm(x,x,n); if(x==n-1) c=false;} if(c) return false;} return true; };
  for(int k=(int)(9e18/(1<<20)); big.size()<12; k--){ int p=k*(1LL<<20)+1; if(isprime(p)) big.push_back(p); }
  mt19937_64 rng(31);
  for(int p:big){ if(!isprime(p)){printf("not prime %lld\n",p);continue;} for(int it=0;it<500;it++){ int x=rng()%p; int a=mulm(x,x,p); int r=sqrt_mod(a,p); if(r<0||mulm(r,r,p)!=a){printf("big p=%lld\n",p);return 1;} int b=rng()%p; int rb=sqrt_mod(b,p); if(rb>=0 && mulm(rb,rb,p)!=b){puts("big b");return 1;} cases+=2; } }
  printf("ts ok %lld\n",cases);
}
