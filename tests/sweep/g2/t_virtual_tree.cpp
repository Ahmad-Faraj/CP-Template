#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Virtual_Tree.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<4000;it++){ int n=rnd(1,9), root=rnd(1,n); auto e=gen_tree(n,it%4);
    Virtual_Tree vt(n); for(auto [u,v,w]:e) vt.add_edge(u,v,w); vt.build(root); Brute b(n,e,root);
    for(int q=0;q<6;q++){
      int k=rnd(0,n+2); vector<int> keys; for(int i=0;i<k;i++) keys.push_back(rnd(1,n));
      auto nodes=vt.make(keys);
      // expected set: keys + pairwise lcas
      set<int> ex; for(int a:keys) for(int c:keys) ex.insert(b.lca(a,c));
      set<int> got(nodes.begin(),nodes.end()); assert(got==ex); assert(got.size()==nodes.size());
      for(size_t i=1;i<nodes.size();i++) assert(vt.tin[nodes[i-1]]<vt.tin[nodes[i]]);
      for(size_t i=0;i<nodes.size();i++){ int x=nodes[i];
        if(i==0){assert(vt.vpar[x]==-1); assert(vt.len(x)==0); for(int y:nodes) assert(b.anc(x,y)); continue;}
        // vpar = deepest node of set that is a proper ancestor
        int bp=-1; for(int y:nodes) if(y!=x && b.anc(y,x) && (bp==-1||b.dep[y]>b.dep[bp])) bp=y;
        assert(vt.vpar[x]==bp); assert(vt.len(x)==b.wd[x]-b.wd[bp]); }
      // ch consistent
      for(int x:nodes){ for(int c:vt.ch[x]) assert(vt.vpar[c]==x); }
      int tot=0; for(int x:nodes) tot+=vt.ch[x].size(); assert(tot==max(0LL,(int)nodes.size()-1));
      // nodes not in the set must have no ch and vpar -1
      for(int x=1;x<=n;x++) if(!got.count(x)){ assert(vt.ch[x].empty()); assert(vt.vpar[x]==-1);}
      for(int u=1;u<=n;u++) for(int v=1;v<=n;v++) assert(vt.lca(u,v)==b.lca(u,v) && vt.dist(u,v)==b.wd[u]+b.wd[v]-2*b.wd[b.lca(u,v)]);
      cases++; } }
  printf("cases %lld OK\n",cases); }
