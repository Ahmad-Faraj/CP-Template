#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Path_Intersection.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<3000;it++){ int n=rnd(1,8), root=rnd(1,n); auto e=gen_tree(n,it%4);
    Path_Intersection T(n); for(auto [u,v,w]:e) T.add_edge(u,v); T.build(root); for(auto&x:e)x[2]=1; Brute b(n,e,root);
    auto S=[&](int u,int v){auto p=b.path(u,v); return set<int>(p.begin(),p.end());};
    for(int u=1;u<=n;u++) for(int v=1;v<=n;v++){ assert(T.lca(u,v)==b.lca(u,v)); assert(T.dist(u,v)==(int)S(u,v).size()-1);
      assert(T.is_anc(u,v)==b.anc(u,v)); for(int x=1;x<=n;x++) assert(T.on_path(x,u,v)==(bool)S(u,v).count(x)); }
    for(int q=0;q<60;q++){ int a=rnd(1,n),c=rnd(1,n),d=rnd(1,n),bb=rnd(1,n);
      auto P=S(a,bb),Q=S(c,d); set<int> I; for(int x:P) if(Q.count(x)) I.insert(x);
      auto [x,y]=T.intersect(a,bb,c,d);
      if(I.empty()) assert(x==-1&&y==-1); else { assert(x>0&&y>0); assert(S(x,y)==I); }
      // merge
      pair<int,int> p1={a,bb}, p2={c,d}; auto [mx,my]=T.merge(p1,p2);
      set<int> U=P; for(int z:Q) U.insert(z);
      // brute: does some path contain U? shortest
      int bestsz=INT_MAX; for(int s=1;s<=n;s++) for(int t=1;t<=n;t++){ auto Z=S(s,t); bool ok=true; for(int z:U) ok&=Z.count(z)>0; if(ok) bestsz=min(bestsz,(int)Z.size()); }
      if(bestsz==INT_MAX) assert(mx==-1&&my==-1); else { assert(mx>0); auto Z=S(mx,my); for(int z:U) assert(Z.count(z)); assert((int)Z.size()==bestsz); }
      // fold test: nodes on one path
      int k=rnd(1,4); vector<int> nodes; for(int i=0;i<k;i++) nodes.push_back(rnd(1,n));
      pair<int,int> acc={0,0}; for(int z:nodes) acc=T.merge(acc,{z,z});
      bool br=false; for(int s=1;s<=n&&!br;s++) for(int t=1;t<=n&&!br;t++){auto Z=S(s,t); bool ok=true; for(int z:nodes) ok&=Z.count(z)>0; br|=ok;}
      assert((acc.first!=-1)==br);
    }
    for(int q=0;q<10;q++){ int k=rnd(0,5); vector<pair<int,int>> ps; for(int i=0;i<k;i++) ps.push_back({rnd(1,n),rnd(1,n)});
      auto ne=T.edge_cover(ps), nv=T.node_cover(ps); vector<int> bn(n+1,0),be(n+1,0);
      for(auto [u,v]:ps){ auto p=b.path(u,v); for(int x:p) bn[x]++; for(size_t i=0;i+1<p.size();i++){ int x=p[i],y=p[i+1]; be[b.par[x]==y?x:y]++; } }
      int un=0; for(int v=1;v<=n;v++){ assert(nv[v]==bn[v]); assert(ne[v]==be[v]); un+=be[v]>0; }
      assert(T.union_edges(ps)==un); }
    cases++; }
  printf("cases %lld OK\n",cases); }
