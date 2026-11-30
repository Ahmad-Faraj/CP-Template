#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Rerooting.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<5000;it++){ int n=rnd(1,10); auto e=gen_tree(n,it%4); if(it%5==4&&n>2) e.erase(e.begin()+rnd(0,e.size()-1));
    using T=pair<ll,ll>;
    Rerooting<T> r(n); for(auto [u,v,w]:e) r.add_edge(u,v,w);
    auto ans=r.solve(T{0,0},[](T a,T b){return T{a.first+b.first,a.second+b.second};},[](T x,ll w){return T{x.first,x.second+x.first*w};},[](T x,int v){return T{x.first+1,x.second};});
    Rerooting<ll> r2(n); for(auto [u,v,w]:e) r2.add_edge(u,v,w);
    auto far=r2.solve(0LL,[](ll a,ll b){return max(a,b);},[](ll x,ll w){return x+w;},[](ll x,int v){return x;});
    vector<vector<pair<int,int>>> a(n+1); for(auto [u,v,w]:e) a[u].push_back({v,w}),a[v].push_back({u,w});
    for(int s=1;s<=n;s++){ vector<ll> d(n+1,-1); d[s]=0; vector<int> q{s}; for(size_t i=0;i<q.size();i++) for(auto [v,w]:a[q[i]]) if(d[v]<0) d[v]=d[q[i]]+w,q.push_back(v);
      ll sum=0,cnt=0,mx=0; for(int t=1;t<=n;t++) if(d[t]>=0) sum+=d[t],cnt++,mx=max(mx,d[t]);
      assert(ans[s].first==cnt && ans[s].second==sum); assert(far[s]==mx); }
    cases++; }
  { int n=200000; Rerooting<ll> r(n); for(int i=1;i<n;i++) r.add_edge(i,i+1); auto f=r.solve(0LL,[](ll a,ll b){return max(a,b);},[](ll x,ll w){return x+w;},[](ll x,int v){return x;}); assert(f[1]==n-1&&f[n/2]==n/2); cases++;}
  printf("cases %lld OK\n",cases); }
