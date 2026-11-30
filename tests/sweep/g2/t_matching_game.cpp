#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../08_Game_Theory/Matching_Game.cpp"
mt19937_64 R(6); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  for(int it=0;it<6000;it++){ int n=rnd(1,9), m=rnd(0,18); Matching_Game g(n); vector<vector<int>> adj(n+1);
    vector<pair<int,int>> es;
    for(int i=0;i<m;i++){ int u=rnd(1,n),v=rnd(1,n); g.add_edge(u,v); if(u!=v) adj[u].push_back(v),adj[v].push_back(u),es.push_back({u,v}); }
    g.solve();
    map<pair<int,int>,bool> memo; function<bool(int,int)> win=[&](int v,int mask)->bool{ auto k=make_pair(v,mask); auto it2=memo.find(k); if(it2!=memo.end()) return it2->second;
      bool r=false; for(int w:adj[v]) if(!(mask>>w&1) && !win(w,mask|1LL<<w)){r=true;break;} return memo[k]=r; };
    for(int s=1;s<=n;s++) assert(g.first_wins(s)==win(s,1LL<<s));
    // brute max matching
    int best=0; int E=es.size(); function<void(int,int,int)> rec=[&](int i,int used,int c){ best=max(best,c); if(i==E) return; rec(i+1,used,c); auto [u,v]=es[i]; if(!(used>>u&1)&&!(used>>v&1)) rec(i+1,used|1LL<<u|1LL<<v,c+1); };
    rec(0,0,0); assert(g.max_matching==best);
    cases++; }
  printf("cases %lld OK\n",cases); }
