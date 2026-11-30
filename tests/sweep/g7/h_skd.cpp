#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Smallest_K_Divisors.cpp"
using SK=Smallest_K_Divisors;
signed main(){
  const int L=2000000; vector<int32_t> d(L+1,0); for(int i=1;i<=L;i++) for(int j=i;j<=L;j+=i) d[j]++;
  map<int,int> first; for(int i=1;i<=L;i++) if(!first.count(d[i])) first[d[i]]=i;
  long long cases=0;
  for(int k=1;k<=300;k++){ int s=SK::smallest_exact(k); if(first.count(k)){ if(s!=first[k]){printf("exact k=%lld got %lld exp %lld\n",k,s,first[k]);return 1;} } else if(s!=-1 && s<=L){printf("exact k=%lld got %lld (none <=L)\n",k,s);return 1;} cases++;
    for(int md: {1000000007LL, 998244353LL}) if(s!=-1){ if(SK::smallest_exact_mod(k,md)!=s%md){printf("mod k=%lld got %lld exp %lld\n",k,SK::smallest_exact_mod(k,md),s%md);return 1;} cases++; } }
  // more k, compare exact vs mod where exact <= 1e18
  for(int k=1;k<=20000;k++){ int s=SK::smallest_exact(k); if(s!=-1){ int md=1000000007; if(SK::smallest_exact_mod(k,md)!=s%md){printf("mod2 k=%lld got %lld exp %lld\n",k,SK::smallest_exact_mod(k,md),s%md);return 1;} cases++; } }
  // limit param
  if(SK::smallest_exact(6,11)!=-1 || SK::smallest_exact(6,12)!=12) {puts("limit");return 1;}
  // max_divisors brute
  pair<int,int> best={1,1}; for(int N=1;N<=L;N++){ if(d[N]>best.first) best={d[N],N}; if(N<=3000||N%9973==0){ auto r=SK::max_divisors(N); if(r!=best){printf("maxd N=%lld got %lld %lld exp %lld %lld\n",N,r.first,r.second,best.first,best.second);return 1;} cases++; } }
  auto r=SK::max_divisors((int)1e18); printf("maxd 1e18 = %lld at %lld\n",r.first,r.second); if(r.first!=103680) return 1;
  printf("k=1e12 mod: %lld\n",SK::smallest_exact_mod(1000000000000LL,1000000007));
  printf("skd ok %lld\n",cases);
}
