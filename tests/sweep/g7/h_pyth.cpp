#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Pythagorean_Triples.cpp"
using PT=Pythagorean_Triples;
signed main(){
  long long cases=0;
  for(int N=-2;N<=700;N++){
    set<array<int,3>> bp, ba; 
    for(int a=1;a<=N;a++) for(int b=a+1;b<=N;b++){ int c2=a*a+b*b; int c=PT::isq(c2); if(c*c==c2 && c<=N){ ba.insert({a,b,c}); if(__gcd(a,b)==1) bp.insert({a,b,c}); } }
    set<array<int,3>> gp, ga; int dup=0;
    PT::for_each_primitive(N,[&](int a,int b,int c){ if(a*a+b*b!=c*c||a%2==0||b%2) dup=1; if(!gp.insert({min(a,b),max(a,b),c}).second) dup=1; });
    PT::for_each_triple(N,[&](int a,int b,int c){ if(!ga.insert({min(a,b),max(a,b),c}).second) dup=1; });
    if(dup||gp!=bp||ga!=ba){printf("list N=%lld\n",N);return 1;}
    if(PT::count_primitive(N)!=(int)bp.size()||PT::count_all(N)!=(int)ba.size()){printf("count N=%lld %lld %zu %lld %zu\n",N,PT::count_primitive(N),bp.size(),PT::count_all(N),ba.size());return 1;}
    cases+=4;
  }
  // large: compare count_primitive with for_each count
  for(int N: {1000000LL, 9999991LL, 100000000LL}){ int c=0; PT::for_each_primitive(N,[&](int,int,int){c++;}); if(c!=PT::count_primitive(N)){printf("big %lld\n",N);return 1;} int ca=0; if(N<=10000000){PT::for_each_triple(N,[&](int,int,int){ca++;}); if(ca!=PT::count_all(N)){puts("bigall");return 1;}} cases++; }
  printf("cp(1e12)=%lld\n",PT::count_primitive(1000000000000LL));
  printf("pyth ok %lld\n",cases);
}
