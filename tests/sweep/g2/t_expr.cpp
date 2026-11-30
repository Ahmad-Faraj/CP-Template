#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Expression_Parsing.cpp"
mt19937_64 R(10); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
// brute: recursive descent parser
struct P{ string s; size_t i=0; char peek(){ while(i<s.size()&&s[i]==' ') i++; return i<s.size()?s[i]:0; }
  ll ipow(ll a,ll b){ ll r=1; for(int k=0;k<b;k++) r*=a; return b<0?1:r; }
  ll expr(){ ll v=term(); while(peek()=='+'||peek()=='-'){ char c=s[i++]; ll t=term(); v= c=='+'?v+t:v-t; } return v; }
  ll term(){ ll v=unary(); while(peek()=='*'||peek()=='/'||peek()=='%'){ char c=s[i++]; ll t=unary(); if(t==0) throw 1; v= c=='*'?v*t: c=='/'?v/t: v%t; } return v; }
  ll unary(){ if(peek()=='-'){ i++; return -unary(); } if(peek()=='+'){ i++; return unary(); } return power(); }
  ll power(){ ll b=prim(); if(peek()=='^'){ i++; ll e=unary(); if(e>4) throw 1; return ipow(b,e); } return b; }
  ll prim(){ if(peek()=='('){ i++; ll v=expr(); peek(); i++; return v; } ll v=0; peek(); while(i<s.size()&&isdigit(s[i])) v=v*10+(s[i++]-'0'); return v; } };
string gen(int d){ int t=rnd(0,d<=0?1:6); if(t<=1) return to_string(rnd(0,9));
  if(t==2) return "("+gen(d-1)+")"; if(t==3) return string(rnd(0,1)?"-":"+")+gen(d-1);
  const char*ops="+-*/%^"; char o=ops[rnd(0,5)]; string a=gen(d-1),b=gen(d-1); if(o=='^') b=to_string(rnd(0,3)); return a+(rnd(0,2)?"":" ")+o+b; }
signed main(){ long long cases=0;
  for(int it=0;it<200000;it++){ string s=gen(rnd(0,4)); P p{s}; ll ex; try{ ex=p.expr(); if(llabs(ex)>(ll)1e15) continue; }catch(...){continue;}
    ll got=Expression_Parsing<ll>::evaluate(s); if(got!=ex){ printf("%s got %lld exp %lld\n",s.c_str(),got,ex); return 1;} cases++; }
  assert(Expression_Parsing<ll>::evaluate("2*(3+-4)^2")==2); assert(Expression_Parsing<ll>::evaluate("2^3^2")==512); assert(Expression_Parsing<ll>::evaluate("-2^2")==-4);
  assert(fabs(Expression_Parsing<double>::evaluate("1.5/(2-0.5)")-1)<1e-12); assert(fabs(Expression_Parsing<double>::evaluate("2^0.5")-sqrt(2.0))<1e-12);
  assert(Expression_Parsing<ll>::evaluate(" 123456789012 * 10 ")==1234567890120LL);
  printf("cases %lld OK\n",cases); }
