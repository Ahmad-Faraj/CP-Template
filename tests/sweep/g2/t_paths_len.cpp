#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Paths_Of_Each_Length.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<4000;it++){ int n= it<2000? rnd(1,9) : rnd(60,200); auto e=gen_tree(n,it%4);
    bool forest = it%5==4 && n>2; if(forest) e.erase(e.begin()+rnd(0,e.size()-1));
    Paths_Of_Each_Length T(n); for(auto [u,v,w]:e) T.add_edge(u,v); auto c=T.solve();
    vector<vector<int>> a(n+1); for(auto [u,v,w]:e) a[u].push_back(v),a[v].push_back(u);
    vector<ll> ex(max(n,1LL),0); ex[0]=n;
    for(int s=1;s<=n;s++){ vector<int> d(n+1,-1); d[s]=0; vector<int> q{s}; for(size_t i=0;i<q.size();i++) for(int v:a[q[i]]) if(d[v]<0) d[v]=d[q[i]]+1,q.push_back(v);
      for(int t=s+1;t<=n;t++) if(d[t]>0) ex[d[t]]++; }
    if(c!=ex){ printf("n=%lld forest=%d\n",n,forest); return 1;} cases++; }
  { int n=200000; Paths_Of_Each_Length T(n); for(int i=1;i<n;i++) T.add_edge(i,i+1); auto c=T.solve(); for(int k=1;k<n;k++) assert(c[k]==n-k); cases++; }
  { int n=200000; Paths_Of_Each_Length T(n); for(int i=2;i<=n;i++) T.add_edge(1,i); auto c=T.solve(); assert(c[1]==n-1 && c[2]==(ll)(n-1)*(n-2)/2); cases++; }
  printf("cases %lld OK\n",cases); }
