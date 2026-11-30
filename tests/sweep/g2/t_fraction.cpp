#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Fraction.cpp"
mt19937_64 R(11); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
typedef __int128 I;
signed main(){ long long cases=0;
  auto chk=[&](Fraction f, I n, I d){ if(d<0) n=-n,d=-d; I g=n<0?-n:n, b=d; while(b){I t=g%b; g=b; b=t;} n/=g,d/=g; assert(f.num==(ll)n && f.den==(ll)d && f.den>0); };
  for(int it=0;it<200000;it++){ ll a=rnd(-6,6),b=rnd(-6,6),c=rnd(-6,6),d=rnd(-6,6); if(!b||!d) continue;
    Fraction x(a,b), y(c,d); chk(x,a,b); chk(x+y,(I)a*d+(I)c*b,(I)b*d); chk(x-y,(I)a*d-(I)c*b,(I)b*d); chk(x*y,(I)a*c,(I)b*d); if(c) chk(x/y,(I)a*d,(I)b*c); chk(-x,-a,b);
    assert((x<y)==((long double)a/b<(long double)c/d)); assert((x==y)==((I)a*d==(I)c*b)); assert((x<=y)==!(y<x)); assert((x>y)==(y<x)); assert((x!=y)==!(x==y)); assert((x>=y)==!(x<y));
    Fraction z=x; z+=y; z-=y; assert(z==x); z*=y; if(c){ z/=y; assert(z==x);} cases++; }
  // big intermediates
  ll P=999999937, Q=1000000007; Fraction a(P,Q), b(Q,P); auto c=a*b; assert(c.num==1&&c.den==1);
  Fraction big((ll)1e18,3), sm(1,(ll)1e18); auto s=big*sm; assert(s.num==1&&s.den==3);
  Fraction h((ll)1e18-1,(ll)1e18); assert(h<Fraction(1)); assert(Fraction(0,-5).den==1);
  map<Fraction,int> mp; mp[Fraction(1,2)]++; mp[Fraction(2,4)]++; mp[Fraction(-1,-2)]++; assert(mp.size()==1&&mp.begin()->second==3);
  ostringstream os; os<<Fraction(-6,4)<<" "<<Fraction(4,2); assert(os.str()=="-3/2 2");
  assert(fabs(Fraction(1,3).to_double()-1.0/3)<1e-15);
  printf("cases %lld OK\n",cases); }
