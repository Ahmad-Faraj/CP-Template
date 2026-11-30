#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Permutation_Kth_Root.cpp"
mt19937_64 R(14); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
vector<int> pw(const vector<int>&q, ll k){ int n=q.size(); vector<int> r(n),b=q; iota(r.begin(),r.end(),0); while(k){ if(k&1){ vector<int> t(n); for(int i=0;i<n;i++) t[i]=b[r[i]]; r=t;} vector<int> t(n); for(int i=0;i<n;i++) t[i]=b[b[i]]; b=t; k>>=1;} return r; }
signed main(){ long long cases=0;
  for(int n=1;n<=7;n++){ vector<int> q(n); iota(q.begin(),q.end(),0); vector<vector<int>> all; do all.push_back(q); while(next_permutation(q.begin(),q.end()));
    for(ll k:{0LL,1LL,2LL,3LL,4LL,6LL,8LL,12LL,60LL,(ll)1e18,999999999999999989LL, 720720LL}){ set<vector<int>> roots_of; for(auto&x:all) roots_of.insert(pw(x,k));
      for(auto&p:all){ auto r=kth_root(p,k); bool ex=roots_of.count(p); assert(has_kth_root(p,k)==ex); if(ex){ assert((int)r.size()==n); assert(pw(r,k)==p);} else assert(r.empty()); cases++; } } }
  for(int it=0;it<300;it++){ int n=rnd(50,2000); vector<int> q(n); iota(q.begin(),q.end(),0); shuffle(q.begin(),q.end(),R); ll k=rnd(1,(ll)1e18); auto p=pw(q,k); auto r=kth_root(p,k); assert(!r.empty()&&pw(r,k)==p); cases++; }
  printf("cases %lld OK\n",cases); }
