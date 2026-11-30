#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../03_Trees/Binary_Lifting.cpp"
mt19937_64 R(1);
int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){
  long long cases=0;
  { vector<int> e; Binary_Lifting f(e); cases++; }
  for(int it=0;it<5000;it++){
    int n=rnd(1,9); vector<int> nx(n); vector<ll> val(n);
    for(int i=0;i<n;i++) nx[i]=rnd(0,n-1), val[i]=rnd(-5,5);
    if(it%7==0) for(int i=0;i<n;i++) nx[i]=i;
    if(it%11==0) for(int i=0;i<n;i++) nx[i]=(i+1)%n;
    Binary_Lifting f(nx,val);
    for(int v=0;v<n;v++){
      int u=v; ll s=0;
      for(int k=0;k<60;k++){ assert(f.jump(v,k)==u); assert(f.sum(v,k)==s); s+=val[u]; u=nx[u]; }
      // big k
      ll K=rnd(0,(ll)1e18); ll per=0; // brute: tail+cycle
      int x=v; map<int,int> seen; vector<int> path; ll ps=0; vector<ll> pre{0};
      while(!seen.count(x)){seen[x]=path.size(); path.push_back(x); pre.push_back(pre.back()+val[x]); x=nx[x];}
      int st=seen[x], L=path.size()-st; per=pre[path.size()]-pre[st];
      int expect; ll es;
      if(K<(ll)path.size()) expect=path[K], es=pre[K];
      else { ll r=(K-st)%L, q=(K-st)/L; expect=path[st+r]; es=pre[st]+q*per+(pre[st+r]-pre[st]); }
      assert(f.jump(v,K)==expect); assert(f.sum(v,K)==es);
      assert(f.tail[v]==st); assert(f.entry[v]==path[st]); assert(f.cyc_len[f.cyc[v]]==L);
      for(int w=0;w<n;w++){ ll br=-1; int y=v; for(int k=0;k<40;k++){ if(y==w){br=k;break;} y=nx[y]; }
        assert(f.reach(v,w)==br); }
    }
    cases++;
  }
  // near limits: n=1 self loop, big sum
  { Binary_Lifting f(vector<int>{0}, vector<ll>{9}); assert(f.sum(0,(ll)1e18)==(ll)9e18); assert(f.jump(0,(ll)1e18)==0);}
  printf("cases %lld OK\n",cases);
}
