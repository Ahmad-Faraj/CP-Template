#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../08_Game_Theory/Partisan_Hackenbush.cpp"
mt19937_64 R(8); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
typedef long double LD; const LD INFV=1e18;
LD simplest(LD a,LD b){ // a<b, a may be -INF, b INF
  if(a<0&&b>0) return 0;
  if(a>=0){ LD n=floorl(a)+1; if(n<b) return n; } else { LD n=ceill(b)-1; if(n>a) return n; }
  for(int k=1;k<60;k++){ LD d=ldexpl(1,-k); LD m=floorl(a/d)+1; if(m*d<b) return m*d; }
  assert(0); }
int n; vector<int> par,col; // edge i connects node i to par[i], nodes 2..n, root 1
map<int,LD> memo;
LD val(int mask){ if(memo.count(mask)) return memo[mask];
  LD L=-INFV,Rr=INFV;
  for(int i=2;i<=n;i++) if(mask>>i&1){ int nm=mask&~(1<<i); // remove edge i, then drop disconnected
      int keep=0; for(int v=2;v<=n;v++){ int u=v; bool ok=true; while(u!=1){ if(!(nm>>u&1)){ok=false;break;} u=par[u]; } if(ok) keep|=1<<v; }
      LD x=val(keep); if(col[i]==0) L=max(L,x); else Rr=min(Rr,x); }
  assert(L<Rr); return memo[mask]=simplest(L,Rr); }
signed main(){ long long cases=0;
  for(int it=0;it<4000;it++){ n=rnd(1,8); par.assign(n+1,0); col.assign(n+1,0); memo.clear();
    vector<int> lab(n); iota(lab.begin(),lab.end(),1); shuffle(lab.begin()+1,lab.end(),R); // lab[0]=root label? use random root
    int rootl=rnd(1,n); vector<int> perm(n+1); { vector<int> p(n); iota(p.begin(),p.end(),1); shuffle(p.begin(),p.end(),R); for(int i=1;i<=n;i++) perm[i]=p[i-1]; }
    Partisan_Hackenbush h(n);
    for(int i=2;i<=n;i++){ par[i]= it%3==0? i-1 : rnd(1,i-1); col[i]=rnd(0,1); h.add_edge(perm[par[i]],perm[i],col[i]); }
    int full=0; for(int i=2;i<=n;i++) full|=1<<i;
    LD ex=val(full); auto v=h.value(perm[1]);
    if(fabsl(v.to_double()-ex)>1e-12){ printf("mismatch got %Lf exp %Lf\n",v.to_double(),ex); return 1; }
    assert(v.sign()==(ex>0?1:ex<0?-1:0));
    if(it%3==0){ vector<int> c; for(int i=2;i<=n;i++) c.push_back(col[i]); auto s=Partisan_Hackenbush::stalk(c); assert(fabsl(s.to_double()-ex)<1e-12); }
    // sum with another stalk
    vector<int> c2; int L=rnd(0,4); for(int i=0;i<L;i++) c2.push_back(rnd(0,1)); auto s2=Partisan_Hackenbush::stalk(c2); auto sum=v; sum+=s2;
    assert(fabsl(sum.to_double()-(ex+s2.to_double()))<1e-12); LD sd=ex+s2.to_double(); assert(sum.sign()==(sd>1e-15?1:sd<-1e-15?-1:0));
    cases++; }
  { auto s=Partisan_Hackenbush::stalk({0,0,1}); assert(fabsl(s.to_double()-1.5)<1e-15); }
  // deep path alternating: value exact? just check no crash on n=2e5
  { int N=200000; Partisan_Hackenbush h(N); for(int i=1;i<N;i++) h.add_edge(i,i+1,i%2); auto v=h.value(1); assert(v.sign()==-1); cases++; }
  printf("cases %lld OK\n",cases); }
