#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Integer_Roots.cpp"
signed main(){ using IR=Integer_Roots; typedef unsigned long long U;
  for(U n: {0ULL,1ULL,2ULL,100ULL,~0ULL,1000000000000000000ULL}) for(int k: {1,2,3,4,5,7,13,40,63,64,70}){ auto t=clock(); U r=IR::root_floor(n,k); double s=(clock()-t)*1.0/CLOCKS_PER_SEC; if(s>0.01) printf("slow n=%llu k=%lld %.3f\n",n,k,s); }
  auto t=clock(); for(U n=0;n<3000;n++) IR::perfect_power(n); printf("pp %.3f\n",(clock()-t)*1.0/CLOCKS_PER_SEC); }
