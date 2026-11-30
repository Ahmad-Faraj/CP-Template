#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Stern_Brocot.cpp"
using SB=Stern_Brocot; using F=SB::Frac;
signed main(){
  mt19937_64 rng(17); long long cases=0;
  // continued fraction + convergents
  for(int it=0;it<20000;it++){ int q=1+rng()%50, p=(int)(rng()%201)-100; if(it%7==0) p=0; auto a=SB::continued_fraction(p,q); auto cv=SB::convergents(a);
    if(a.empty()){puts("empty cf");return 1;} int g=__gcd(llabs(p),q); F last=cv.back(); if(last.p!=p/g||last.q!=q/g){printf("cf p=%lld q=%lld -> %lld/%lld\n",p,q,last.p,last.q);return 1;}
    if(a[0]!=SB::floor_div(p,q)) {puts("a0");return 1;} for(size_t i=1;i<a.size();i++) if(a[i]<1){puts("ai");return 1;} cases++; }
  // best_approx
  for(int it=0;it<20000;it++){ int q=1+rng()%60, p=(int)(rng()%241)-120, N=1+rng()%40; if(it%5==0) p=0;
    // brute
    int bp=0,bq=0; for(int q2=1;q2<=N;q2++){ int fl=SB::floor_div(p*q2,q); for(int p2=fl;p2<=fl+1;p2++){ if(!bq){bp=p2;bq=q2;continue;}
        // compare |p/q - p2/q2| vs |p/q - bp/bq|  -> |p q2 - p2 q| / q2  vs |p bq - bp q| / bq
        int d1=llabs(p*q2-p2*q), d2=llabs(p*bq-bp*q); if(d1*bq < d2*q2 || (d1*bq==d2*q2 && q2<bq && p2*bq!=bp*q)) {bp=p2;bq=q2;} } }
    int g=__gcd(llabs(bp),bq); bp/=g; bq/=g;
    F r=SB::best_approx(p,q,N); if(r.p!=bp||r.q!=bq){printf("approx p=%lld q=%lld N=%lld got %lld/%lld exp %lld/%lld\n",p,q,N,r.p,r.q,bp,bq);return 1;} cases++; }
  // search
  for(int it=0;it<20000;it++){ int N=1+rng()%25; bool one=rng()%2; int A=rng()%(one?30:30*N+2), B=1+rng()%30; bool strict=rng()%2;
    auto pred=[&](F f){ return strict ? f.p*B > A*f.q : f.p*B >= A*f.q; };
    int bp=-1,bq=-1; for(int q2=1;q2<=N;q2++) for(int p2=0;p2<=(one?q2:N);p2++){ if(p2>N) continue; if(!pred({p2,q2})) continue; if(bq<0 || p2*bq < bp*q2){bp=p2;bq=q2;} }
    if(bq>0){int g=__gcd(bp,bq); bp/=g; bq/=g;}
    int calls=0; F r=SB::search([&](F f){calls++; return pred(f);},N,one);
    if(r.p!=bp||r.q!=bq){printf("search N=%lld one=%d A=%lld B=%lld strict=%d got %lld/%lld exp %lld/%lld\n",N,(int)one,A,B,(int)strict,r.p,r.q,bp,bq);return 1;}
    if(calls>200){printf("too many calls %lld\n",calls);return 1;} cases++; }
  // large
  { F r=SB::best_approx(314159265358979323LL,100000000000000000LL,1000000); printf("pi approx %lld/%lld\n",r.p,r.q);
    int N=1000000000000000000LL; F s=SB::search([&](F f){ return (__int128)f.p*f.p >= (__int128)2*f.q*f.q; },N,false); printf("sqrt2 ~ %lld/%lld\n",s.p,s.q); }
  printf("sb ok %lld\n",cases);
}
