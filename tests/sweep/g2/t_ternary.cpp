#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Ternary_Search.cpp"
mt19937_64 R(16); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  for(int it=0;it<20000;it++){ ll lo=rnd(-50,50), hi=lo+rnd(0,60); ll c=rnd(lo,hi), w=rnd(0,3), a=rnd(1,3);
    // V shape with flat bottom [c, c+w]
    auto f=[&](ll x)->ll{ return x<c? a*(c-x) : x>c+w? a*(x-c-w) : 0; };
    ll best=lo; for(ll x=lo;x<=hi;x++) if(f(x)<f(best)) best=x; assert(ternary_min(lo,hi,f)==best);
    auto g=[&](ll x)->ll{ return -f(x); }; assert(ternary_max(lo,hi,g)==best); cases++; }
  { auto f=[](ll x){ return (x-(ll)7e17)*(__int128)(x-(ll)7e17) > 0 ? (ll)1 : (ll)0; }; ll lo=-(ll)1e18, hi=(ll)1e18; assert(ternary_min(lo,hi,[](ll x){ return x>(ll)3e17? x-(ll)3e17 : (ll)3e17-x; })==(ll)3e17); cases++; }
  for(int it=0;it<2000;it++){ double c=rnd(-1000,1000)/7.0; auto f=[&](double x){ return (x-c)*(x-c)+1; };
    assert(fabs(ternary_min_real(-200,200,f)-c)<1e-6); assert(fabs(ternary_max_real(-200,200,[&](double x){return -f(x);})-c)<1e-6);
    assert(fabs(golden_min(-200,200,f)-c)<1e-6); assert(fabs(golden_max(-200,200,[&](double x){return -f(x);})-c)<1e-6);
    assert(fabs(golden_min(-200.0,200.0,[&](double x){return fabs(x-c);})-c)<1e-6); cases++; }
  assert(ternary_min(5,5,[](ll x){return x;})==5);
  printf("cases %lld OK\n",cases); }
