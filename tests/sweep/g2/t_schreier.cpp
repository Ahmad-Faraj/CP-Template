#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Schreier_Sims.cpp"
mt19937_64 R(15); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  for(int it=0;it<3000;it++){ int n=rnd(1,6), g=rnd(0,3); vector<vector<int>> gens;
    for(int i=0;i<g;i++){ vector<int> p(n); iota(p.begin(),p.end(),0); int t=rnd(0,2); if(t==0) shuffle(p.begin(),p.end(),R); else if(t==1&&n>1){ int a=rnd(0,n-1),b=rnd(0,n-1); swap(p[a],p[b]); } gens.push_back(p); if(rnd(0,4)==0) gens.push_back(p); }
    Schreier_Sims S(n,gens);
    vector<int> id(n); iota(id.begin(),id.end(),0); set<vector<int>> G{id}; vector<vector<int>> q{id};
    for(size_t i=0;i<q.size();i++) for(auto&h:gens){ auto r=Schreier_Sims::mul(q[i],h); if(G.insert(r).second) q.push_back(r); }
    assert(S.order()==(ll)G.size()); assert(S.order_mod(1000000007)==(ll)G.size()%1000000007); assert(S.order_mod(7)==(ll)G.size()%7);
    ll pr=1; for(ll x:S.level_sizes()) pr*=x; assert(pr==(ll)G.size());
    vector<int> p=id; do assert(S.contains(p)==(bool)G.count(p)); while(next_permutation(p.begin(),p.end()));
    cases++; }
  // known: S_10 by (0 1) and (0 1 ... 9): 10!; A_8 by 3-cycles
  { int n=10; vector<int> a(n),b(n); iota(a.begin(),a.end(),0); swap(a[0],a[1]); for(int i=0;i<n;i++) b[i]=(i+1)%n; Schreier_Sims S(n,{a,b}); assert(S.order()==3628800); cases++; }
  { int n=8; vector<vector<int>> gs; for(int i=0;i+2<n;i++){ vector<int> p(n); iota(p.begin(),p.end(),0); p[i]=i+1,p[i+1]=i+2,p[i+2]=i; gs.push_back(p);} Schreier_Sims S(n,gs); assert(S.order()==20160); cases++; }
  { int n=25; vector<int> a(n),b(n); iota(a.begin(),a.end(),0); swap(a[0],a[1]); for(int i=0;i<n;i++) b[i]=(i+1)%n; Schreier_Sims S(n,{a,b}); ll f=1; const ll M=1000000007; for(int i=1;i<=25;i++) f=f*i%M; assert(S.order_mod(M)==f); cases++; }
  printf("cases %lld OK\n",cases); }
