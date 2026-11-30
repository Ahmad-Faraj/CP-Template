#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Prufer_Code.cpp"
#include "tree_common.h"
const ll MOD=998244353;
// brute: enumerate all prufer-free labelled trees via all edge subsets for n<=6
signed main(){ long long cases=0;
  for(int it=0;it<5000;it++){ int n=rnd(1,10); auto e=gen_tree(n,it%4); vector<pair<int,int>> ed; for(auto [u,v,w]:e) ed.push_back({u,v});
    if(rnd(0,1)) for(auto&p:ed) swap(p.first,p.second); shuffle(ed.begin(),ed.end(),R);
    auto code=prufer_encode(n,ed); assert((int)code.size()==max(0LL,n-2));
    // brute encode
    if(n>=3){ set<pair<int,int>> E; vector<int> deg(n+1,0); for(auto [u,v]:ed) E.insert({min(u,v),max(u,v)}),deg[u]++,deg[v]++;
      vector<int> bc; for(int s=0;s<n-2;s++){ int leaf=1; while(deg[leaf]!=1) leaf++; for(auto it2=E.begin();it2!=E.end();++it2) if(it2->first==leaf||it2->second==leaf){ int o=it2->first^it2->second^leaf; bc.push_back(o); deg[o]--; deg[leaf]--; E.erase(it2); break;} }
      assert(bc==code); }
    if(n>=2){ auto d=prufer_decode(code); set<pair<int,int>> A,B; for(auto [u,v]:ed) A.insert({min(u,v),max(u,v)}); for(auto [u,v]:d) B.insert({min(u,v),max(u,v)}); assert(A==B); }
    cases++; }
  { auto d=prufer_decode({}); assert(d.size()==1 && min(d[0].first,d[0].second)==1 && max(d[0].first,d[0].second)==2); assert(prufer_encode(1,{}).empty()); }
  // counting: n<=6 enumerate all codes
  for(int n=1;n<=7;n++){ int L=max(0LL,n-2); ll tot=1; for(int i=0;i<L;i++) tot*=n; map<vector<int>,ll> bydeg; ll trees=0;
    vector<int> c(L,1); for(ll idx=0;idx<tot;idx++){ ll x=idx; for(int i=0;i<L;i++) c[i]=x%n+1,x/=n;
      vector<int> deg(n+1,0); if(n==1){} else if(n==2){deg[1]=deg[2]=1;} else { auto d=prufer_decode(c); for(auto [u,v]:d) deg[u]++,deg[v]++; } bydeg[deg]++; trees++; }
    assert(count_labeled_trees(n,MOD)==trees%MOD);
    for(auto [deg,cnt]:bydeg) assert(count_with_degrees(deg,MOD)==cnt%MOD);
    vector<int> bad(n+1,1); bad[1]=n; if(n>2) assert(count_with_degrees(bad,MOD)==0);
    cases++; }
  // count_connect: brute by enumerating spanning trees containing given forest of components (cliques ignored): use Prufer enumerate trees and check edges between comps form tree on comps
  for(int n=1;n<=7;n++) for(int t=0;t<5;t++){ vector<int> comp(n+1); int k=rnd(1,n); for(int i=1;i<=n;i++) comp[i]= i<=k? i: rnd(1,k);
    vector<ll> sz(k,0); for(int i=1;i<=n;i++) sz[comp[i]-1]++;
    // count sets of k-1 edges between distinct comps connecting them: brute over edge subsets
    vector<pair<int,int>> cand; for(int u=1;u<=n;u++) for(int v=u+1;v<=n;v++) if(comp[u]!=comp[v]) cand.push_back({u,v});
    ll cnt=0; int m=cand.size(); if(k==1) cnt=1; else if(m<=21) for(int mask=0;mask<(1<<m);mask++) if(__builtin_popcount(mask)==k-1){ vector<int> d(k+1); iota(d.begin(),d.end(),0); function<int(int)> f=[&](int x){return d[x]==x?x:d[x]=f(d[x]);}; bool ok=true; for(int i=0;i<m;i++) if(mask>>i&1){int a=f(comp[cand[i].first]),b=f(comp[cand[i].second]); if(a==b) ok=false; d[a]=b;} cnt+=ok; } else continue;
    assert(count_connect(sz,n,MOD)==cnt%MOD); cases++; }
  printf("cases %lld OK\n",cases); }
