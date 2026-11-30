#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Tree_Path_Hash.cpp"
#include "tree_common.h"
signed main(){ long long cases=0;
  for(int it=0;it<3000;it++){ int n=rnd(1,9), root=rnd(1,n); auto e=gen_tree(n,it%4);
    Tree_Path_Hash T(n); for(auto [u,v,w]:e) T.add_edge(u,v); for(auto&x:e)x[2]=1; Brute b(n,e,root);
    string val(n+1,'a'); for(int i=1;i<=n;i++) val[i]='a'+rnd(0,1);
    T.build(val,root);
    for(int q=0;q<40;q++){ if(rnd(0,3)==0){ int x=rnd(1,n); char c='a'+rnd(0,2); val[x]=c; T.set(x,c); }
      int u=rnd(1,n),v=rnd(1,n); auto p=b.path(u,v); string s; for(int x:p) s+=val[x];
      assert(T.get(u,v)==T.hash_of(s)); assert(T.len(u,v)==(int)s.size());
      string rs(s.rbegin(),s.rend()); assert(T.is_palindrome(u,v)==(rs==s));
      int c=rnd(1,n),d=rnd(1,n); auto p2=b.path(c,d); string s2; for(int x:p2) s2+=val[x];
      assert((T.get(u,v)==T.get(c,d))==(s==s2)); }
    cases++; }
  { int n=200000; Tree_Path_Hash T(n); for(int i=1;i<n;i++) T.add_edge(i,i+1); vector<int> v(n+1,'z'); T.build(v,1); assert(T.is_palindrome(1,n)); T.set(1,'y'); assert(!T.is_palindrome(1,n)); cases++; }
  printf("cases %lld OK\n",cases); }
