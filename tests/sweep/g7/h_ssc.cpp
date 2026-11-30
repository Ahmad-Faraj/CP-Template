#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Subset_Sum_Count.cpp"
using SS=Subset_Sum_Count;
signed main(){
  mt19937_64 rng(19); long long cases=0;
  for(int it=0;it<4000;it++){
    int n=rng()%9, S=rng()%15, V=1+rng()%12; vector<int> a(n); for(auto&x:a) x=rng()%V; if(it%10==0) for(auto&x:a) x=a.empty()?0:a[0];
    vector<int> br(S+1,0); for(int m=0;m<(1LL<<n);m++){int s=0; for(int i=0;i<n;i++) if(m>>i&1) s+=a[i]; if(s<=S) br[s]++;}
    auto f=SS::count(a,S), g=SS::count_slow(a,S), h=SS::count_slow(a,S,1000000007), h2=SS::count_slow(a,S,2);
    if((int)f.size()!=S+1){puts("size");return 1;}
    for(int s=0;s<=S;s++) if(f[s]!=br[s]%998244353||g[s]!=br[s]||h[s]!=br[s]||h2[s]!=br[s]%2){printf("it=%lld s=%lld\n",it,s);return 1;}
    cases++;
  }
  // larger: count vs count_slow
  for(int it=0;it<20;it++){ int n=rng()%3000, S=1+rng()%5000; vector<int> a(n); for(auto&x:a) x=rng()%(it%2? 50: 6000); auto f=SS::count(a,S), g=SS::count_slow(a,S); if(f!=g){printf("big it=%lld\n",it);return 1;} cases++; }
  { int S=200000; vector<int> a(200000); for(auto&x:a) x=1+rng()%S; auto f=SS::count(a,S); (void)f; cases++; }
  printf("ssc ok %lld\n",cases);
}
