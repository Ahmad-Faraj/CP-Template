#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Dominator_Tree.cpp"
mt19937_64 R(2);
int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){
  long long cases=0;
  for(int it=0;it<20000;it++){
    int n=rnd(1,11), m=rnd(0,25), root=rnd(1,n);
    vector<vector<int>> g(n+1); Dominator_Tree d(n);
    for(int i=0;i<m;i++){int u=rnd(1,n),v=rnd(1,n); g[u].push_back(v); d.add_edge(u,v);}
    auto idom=d.build(root);
    auto reach=[&](int ban){ vector<int> vis(n+1,0); if(ban==root) return vis; vector<int> q{root}; vis[root]=1;
      for(size_t i=0;i<q.size();i++) for(int v:g[q[i]]) if(v!=ban&&!vis[v]) vis[v]=1,q.push_back(v); return vis;};
    auto base=reach(0);
    for(int v=1;v<=n;v++){
      assert(d.reachable(v)==(bool)base[v]);
      if(!base[v]){assert(idom[v]==-1); continue;}
      vector<int> dom; // nodes a dominating v
      for(int a=1;a<=n;a++){ bool dm = a==v || (base[a] && !reach(a)[v]); if(d.dominates(a,v)!=dm){printf("n=%lld root=%lld a=%lld v=%lld got %d\n",n,root,a,v,(int)d.dominates(a,v)); for(int u=1;u<=n;u++) for(int w:g[u]) printf("%lld->%lld ",u,w); puts(""); for(int u=1;u<=n;u++) printf("%lld ",idom[u]); puts(""); return 1;} if(dm) dom.push_back(a);}
      if(v==root){assert(idom[v]==root);continue;}
      // idom = dominator (≠v) dominated by all other strict dominators -> the one with most dominators
      int best=-1,bc=-1; for(int a:dom) if(a!=v){int c=0; for(int b:dom) if(b!=v && d.dominates(b,a)) c++; if(c>bc)bc=c,best=a;}
      assert(idom[v]==best);
    }
    cases++;
  }
  printf("cases %lld OK\n",cases);
}
