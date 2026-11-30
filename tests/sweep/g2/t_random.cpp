#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;
#define int long long
#include "../../../10_Misc/Random.cpp"
signed main(){ long long cases=0;
  for(int it=0;it<100000;it++){ ll l=rand_int(-100,100), r=l+rand_int(0,10); ll x=rand_int(l,r); assert(l<=x&&x<=r); double d=rand_real(-1.5,2.5); assert(d>=-1.5&&d<2.5); cases++; }
  assert(rand_int(7,7)==7); ll x=rand_int(LLONG_MIN,LLONG_MAX); (void)x; (void)rng();
  vector<int> v(100); iota(v.begin(),v.end(),0); shuffle_vec(v); auto s=v; sort(s.begin(),s.end()); for(int i=0;i<100;i++) assert(s[i]==i);
  unordered_map<ll,int,Splitmix_Hash> mp; gp_hash_table<ll,int,Splitmix_Hash> g; unordered_map<pair<ll,ll>,int,Splitmix_Hash> mp2;
  for(ll i=-1000;i<1000;i++) mp[i<<20]++, g[i*(ll)1e15]++, mp2[{i,-i}]++; assert(mp.size()==2000&&g.size()==2000&&mp2.size()==2000); assert(mp2[make_pair(5LL,-5LL)]==1);
  map<ll,int> cnt; for(int i=0;i<60000;i++) cnt[rand_int(1,6)]++; for(auto [k,c]:cnt) assert(c>9000&&c<11000);
  printf("cases %lld OK\n",cases); }
