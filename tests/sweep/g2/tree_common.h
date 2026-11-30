using ll = long long;
mt19937_64 R(3);
int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
// random tree on 1..n; type 0 random, 1 path, 2 star, 3 caterpillar-ish
vector<array<int,3>> gen_tree(int n,int type){
  vector<array<int,3>> e; vector<int> p(n); iota(p.begin(),p.end(),1); shuffle(p.begin(),p.end(),R);
  for(int i=1;i<n;i++){ int par = type==1? i-1 : type==2? 0 : type==3? max(0LL,i-rnd(1,2)) : rnd(0,i-1);
    e.push_back({p[par],p[i],rnd(1,5)}); }
  return e;
}
struct Brute{ int n; vector<int> par,dep; vector<ll> wd;
  Brute(int n,const vector<array<int,3>>&e,int root):n(n),par(n+1,0),dep(n+1,0),wd(n+1,0){
    vector<vector<pair<int,int>>> a(n+1); for(auto [u,v,w]:e) a[u].push_back({v,w}),a[v].push_back({u,w});
    vector<int> q{root},vis(n+1,0); vis[root]=1;
    for(size_t i=0;i<q.size();i++) for(auto [v,w]:a[q[i]]) if(!vis[v]) vis[v]=1,par[v]=q[i],dep[v]=dep[q[i]]+1,wd[v]=wd[q[i]]+w,q.push_back(v);}
  int lca(int u,int v){ while(dep[u]>dep[v]) u=par[u]; while(dep[v]>dep[u]) v=par[v]; while(u!=v) u=par[u],v=par[v]; return u;}
  bool anc(int a,int u){ while(u&&u!=a) u=par[u]; return u==a; }
  vector<int> path(int u,int v){ int l=lca(u,v); vector<int> a,b; while(u!=l) a.push_back(u),u=par[u]; a.push_back(l); while(v!=l) b.push_back(v),v=par[v]; reverse(b.begin(),b.end()); for(int x:b)a.push_back(x); return a;}
};
