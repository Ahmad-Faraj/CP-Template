#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Josephus.cpp"
signed main(){ long long cases=0;
  for(ll n=1;n<=60;n++) for(ll k=1;k<=70;k++){ vector<ll> c(n); iota(c.begin(),c.end(),1); vector<ll> ord; ll p=0; while(!c.empty()){ p=(p+k-1)%c.size(); ord.push_back(c[p]); c.erase(c.begin()+p); }
    assert(removal_order(n,k)==ord); assert(josephus_linear(n,k)==ord.back()); assert(josephus(n,k)==ord.back());
    if(k==2) assert(josephus_k2(n)==ord.back());
    for(ll m=1;m<=n;m++) assert(kth_removed(n,k,m)==ord[m-1]); cases++; }
  // huge n small k vs linear for moderate n
  for(ll n:{1000000LL,999983LL}) for(ll k:{2LL,3LL,7LL}) { assert(josephus(n,k)==josephus_linear(n,k)); cases++; }
  assert(josephus_k2((ll)1e18)==josephus(1e18,2));
  printf("cases %lld OK\n",cases); }
