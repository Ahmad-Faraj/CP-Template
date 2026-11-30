#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../08_Game_Theory/Nim_Variants.cpp"
mt19937_64 R(7); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
map<pair<vector<ll>,int>,bool> M;
// type 0 nim, 1 misere, 2 moore k (k stored in g_k), 3 staircase
int g_k;
bool win(vector<ll> p,int type){ auto key=make_pair(p,type*100+g_k); if(M.count(key)) return M[key];
  bool any=false, r=false; int n=p.size();
  if(type==3){ for(int i=1;i<n&&!r;i++) for(ll c=1;c<=p[i]&&!r;c++){ any=true; auto q=p; q[i]-=c; q[i-1]+=c; if(!win(q,3)) r=true; } return M[key]=r; }
  if(type<=1){ for(int i=0;i<n&&!r;i++) for(ll c=1;c<=p[i]&&!r;c++){ any=true; auto q=p; q[i]-=c; if(!win(q,type)) r=true; } if(!any) r= type==1; return M[key]=r; }
  // moore: choose nonempty subset of <=k piles and positive amounts
  for(int mask=1;mask<(1<<n)&&!r;mask++){ if(__builtin_popcountll(mask)>g_k) continue; bool ok=true; for(int i=0;i<n;i++) if(mask>>i&1&&p[i]==0) ok=false; if(!ok) continue;
    vector<int> idx; for(int i=0;i<n;i++) if(mask>>i&1) idx.push_back(i);
    function<void(int,vector<ll>&)> rec=[&](int j,vector<ll>&q){ if(r) return; if(j==(int)idx.size()){ if(!win(q,2)) r=true; return;} for(ll c=1;c<=p[idx[j]];c++){ q[idx[j]]-=c; rec(j+1,q); q[idx[j]]+=c; } };
    auto q=p; rec(0,q); }
  return M[key]=r; }
signed main(){ long long cases=0;
  for(int it=0;it<3000;it++){ int n=rnd(0,4); vector<ll> p(n); for(auto&x:p) x=rnd(0,it%2?1:4);
    auto sp=p; sort(sp.begin(),sp.end()); g_k=0;
    assert(nim(p)==win(sp,0)); assert(misere_nim(p)==win(sp,1));
    vector<ll> st=p; if(!st.empty()&&rnd(0,1)) st[0]=rnd(0,3); g_k=0; assert(staircase_nim(st)==win(st,3));
    if(n<=3){ g_k=rnd(1,4); auto q=sp; for(auto&x:q) x=min(x,3LL); assert(moore_nim_k(q,g_k)==win(q,2)); }
    cases++; }
  for(ll k=1;k<=6;k++){ auto g=grundy_table(60,[&](int x,const vector<int>&g){ vector<int> o; for(int c=1;c<=k&&c<=x;c++) o.push_back(g[x-c]); return o;});
    for(int x=0;x<60;x++){ assert(g[x]==bachet_grundy(x,k)); assert(bachet(x,k)==(g[x]!=0)); } cases++; }
  auto lg=grundy_table(200,[&](int x,const vector<int>&g){ vector<int> o; for(int y=0;y<x;y++) o.push_back(g[y]); for(int a=1;a<x;a++) o.push_back(g[a]^g[x-a]); return o;});
  for(int x=0;x<200;x++) assert(lg[x]==lasker_grundy(x));
  for(int it=0;it<500;it++){ int n=rnd(1,6); vector<ll> p(n); ll X=0; for(auto&x:p) x=rnd(0,199),X^=lg[x]; assert(lasker_nim(p)==(X!=0)); cases++; }
  // find_period brute
  for(int it=0;it<3000;it++){ int n=rnd(1,14); vector<int> g(n); for(auto&x:g) x=rnd(0,2);
    pair<int,int> best={-1,-1};
    for(int pre=0;pre<n&&best.first<0;pre++) for(int per=1;2*per<=n;per++){ if(n-pre<2*per) continue; bool ok=true; for(int i=pre;i+per<n;i++) ok&=g[i]==g[i+per]; if(ok){best={pre,per};break;} }
    assert(find_period(g)==best); cases++; }
  printf("cases %lld OK\n",cases); }
