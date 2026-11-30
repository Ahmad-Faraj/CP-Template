#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/LCA_O1.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<4000;it++){ int n=rnd(1,9), root=rnd(1,n); auto e=gen_tree(n,it%4);
    LCA_O1 g(n); for(auto [u,v,w]:e) (it&1)? g.add_edge(u,v,w) : g.add_edge(u,v), void();
    if(!(it&1)) for(auto &x:e) x[2]=1;
    g.build(root); Brute b(n,e,root);
    for(int u=1;u<=n;u++) for(int v=1;v<=n;v++){
      assert(g.lca(u,v)==b.lca(u,v)); assert(g.dist(u,v)==b.wd[u]+b.wd[v]-2*b.wd[b.lca(u,v)]);
      assert(g.edges_between(u,v)==b.dep[u]+b.dep[v]-2*b.dep[b.lca(u,v)]); assert(g.is_anc(u,v)==b.anc(u,v));
      assert(g.depth(u)==b.dep[u]); assert(g.par[u]==b.par[u]); }
    cases++; }
  { int n=200000; LCA_O1 g(n); for(int i=1;i<n;i++) g.add_edge(i,i+1,1000000000); g.build(1); assert(g.dist(1,n)==(ll)(n-1)*1000000000); assert(g.lca(n,n-5)==n-5); cases++; }
  printf("cases %lld OK\n",cases); }
