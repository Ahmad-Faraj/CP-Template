#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Long_Path_Decomposition.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<5000;it++){ int n=rnd(1,10), root=rnd(1,n); auto e=gen_tree(n,it%4);
    Long_Path_Decomposition T(n); for(auto [u,v,w]:e) T.add_edge(u,v); T.build(root); for(auto&x:e)x[2]=1; Brute b(n,e,root);
    vector<vector<int>> got(n+1);
    T.run<ll>([&](int v){return 1LL;}, [&](int v, ll*f, const ll*g, int lg){ for(int d=0;d<lg;d++) f[d+1]+=g[d]; },
      [&](int v, ll*f, int lv){ got[v].assign(f,f+lv); });
    for(int v=1;v<=n;v++){ vector<int> cnt(n+1,0); int h=0; for(int u=1;u<=n;u++) if(b.anc(v,u)) cnt[b.dep[u]-b.dep[v]]++, h=max(h,b.dep[u]-b.dep[v]);
      assert(T.len[v]==h+1); cnt.resize(h+1); assert(got[v]==cnt);
      if(T.heavy[v]){ assert(b.par[T.heavy[v]]==v); assert(T.len[T.heavy[v]]==h);} else assert(h==0); }
    cases++; }
  { int n=200000; Long_Path_Decomposition T(n); for(int i=1;i<n;i++) T.add_edge(i,i+1); T.build(1); ll s=0;
    T.run<int>([&](int v){return 1LL;}, [&](int v,int*f,const int*g,int lg){for(int d=0;d<lg;d++) f[d+1]+=g[d];}, [&](int v,int*f,int lv){ s+=lv; });
    assert(s==(ll)n*(n+1)/2); cases++; }
  printf("cases %lld OK\n",cases); }
