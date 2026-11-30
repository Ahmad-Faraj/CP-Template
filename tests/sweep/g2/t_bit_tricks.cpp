#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Bit_Tricks.cpp"
mt19937_64 R(9); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  for(ll n=0;n<=2000;n++){ ll s=0,x=0; for(ll i=0;i<=n;i++) s+=__builtin_popcountll(i),x^=i; assert(count_ones_upto(n)==s); assert(xor_upto(n)==x);
    for(int k=0;k<12;k++){ ll c=0; for(ll i=0;i<=n;i++) c+=i>>k&1; assert(count_bit_k(n,k)==c);} cases++; }
  for(int it=0;it<20000;it++){ ll L=rnd(0,300),Rr=rnd(L,L+rnd(0,300)); if(it%10==0) Rr=L; ll x=0,a=-1,o=0; for(ll i=L;i<=Rr;i++) x^=i,a&=i,o|=i;
    assert(xor_range(L,Rr)==x); assert(and_range(L,Rr)==a); assert(or_range(L,Rr)==o); cases++; }
  // large values near 1e18
  for(int it=0;it<2000;it++){ ll L=rnd((ll)1e18-1000,(ll)1e18),Rr=rnd(L,L+200); ll x=0,a=-1,o=0; for(ll i=L;i<=Rr;i++) x^=i,a&=i,o|=i;
    assert(xor_range(L,Rr)==x); assert(and_range(L,Rr)==a); assert(or_range(L,Rr)==o);
    // count_bit_k at large n: compare difference over small window
    int k=rnd(0,61); ll c=0; for(ll i=L+1;i<=Rr;i++) c+=i>>k&1; assert(count_bit_k(Rr,k)-count_bit_k(L,k)==c); cases++; }
  { ll n=(ll)1e17; ll s=0; for(int k=0;k<62;k++) s+=count_bit_k(n,k); assert(count_ones_upto(n)==s); }
  for(int n=0;n<=7;n++){ vector<int> p(n); iota(p.begin(),p.end(),1); ll k=0; do { assert(kth_permutation(n,k)==p); assert(perm_rank(p)==k); assert(perm_rank_mod(p,1000000007)==k); assert(perm_rank_mod(p,7)==k%7); k++; cases++; } while(next_permutation(p.begin(),p.end())); }
  { vector<int> p(20); iota(p.rbegin(),p.rend(),1); ll f=1; for(int i=1;i<=20;i++) f*=i; assert(perm_rank(p)==f-1); assert(kth_permutation(20,f-1)==p); }
  for(int it=0;it<5000;it++){ ll x=rnd(1,(1LL<<40)); ll y=x+1; while(__builtin_popcountll(y)!=__builtin_popcountll(x)) y++; if(y-x>100000) continue; assert(next_same_popcount(x)==y); cases++; }
  for(ll x=1;x<5000;x++){ ll y=x+1; while(__builtin_popcountll(y)!=__builtin_popcountll(x)) y++; assert(next_same_popcount(x)==y); }
  printf("cases %lld OK\n",cases); }
