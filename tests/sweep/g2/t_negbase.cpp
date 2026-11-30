#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Negative_Base.cpp"
mt19937_64 R(13); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  assert(to_neg_base(6,2)=="11010"); assert(to_neg_base(0,2)=="0");
  for(int b=2;b<=36;b++) for(int it=0;it<3000;it++){ ll n= it<1000? rnd(-500,500) : it<2000? (ll)R() : rnd(LLONG_MIN/2,LLONG_MAX/2);
    if(it==0) n=LLONG_MIN; if(it==1) n=LLONG_MAX;
    string s=to_neg_base(n,b); assert(s[0]!='0'||s=="0"); for(char c:s){ int d=isdigit(c)?c-'0':c-'A'+10; assert(d>=0&&d<b);} assert(from_neg_base(s,b)==n);
    ll m=rnd(-(ll)1e17,(ll)1e17), k=rnd(-(ll)1e17,(ll)1e17); if(it<500) m=rnd(-50,50),k=rnd(-50,50);
    string A=to_neg_base(m,b), B=to_neg_base(k,b); if(rnd(0,1)) A="00"+A;
    assert(neg_base_add(A,B,b)==to_neg_base(m+k,b)); assert(neg_base_sub(A,B,b)==to_neg_base(m-k,b)); assert(neg_base_negate(A,b)==to_neg_base(-m,b));
    cases++; }
  // long strings: add string to its negation = 0
  { string s; for(int i=0;i<100000;i++) s+=char('0'+rnd(0,1)); s[0]='1'; assert(neg_base_add(s,neg_base_negate(s,2),2)=="0"); assert(neg_base_sub(s,s,2)=="0"); cases++; }
  printf("cases %lld OK\n",cases); }
