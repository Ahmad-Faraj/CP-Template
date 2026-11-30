#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Graph_Counting.cpp"
int fnd(vector<int>&p,int x){ return p[x]==x?x:p[x]=fnd(p,p[x]); }
signed main(){ long long cases=0,fails=0; const int B=5;
    // brute counts exact
    vector<ll> G(B+1),CON(B+1),EV(B+1),DAG(B+1),TC(B+1),BIP(B+1),CB(B+1),FOR(B+1); vector<vector<ll>> FWR(B+1,vector<ll>(B+2,0));
    for(int n=0;n<=B;n++){ vector<pair<int,int>> E; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) E.push_back({i,j}); int e=E.size();
        for(int mask=0;mask<(1<<e);mask++){ G[n]++; vector<int> deg(n,0),par(n); iota(par.begin(),par.end(),0); bool cyc=false; int comps=n;
            for(int t=0;t<e;t++) if(mask>>t&1){ auto [u,v]=E[t]; deg[u]++,deg[v]++; int a=fnd(par,u),b=fnd(par,v); if(a==b) cyc=true; else par[a]=b,comps--; }
            if(n>0 && comps==1) CON[n]++; bool ev=true; for(int d:deg) if(d&1) ev=false; EV[n]+=ev;
            int tc=0; for(int col=0;col<(1<<n);col++){ bool ok=true; for(int t=0;t<e;t++) if(mask>>t&1){ auto [u,v]=E[t]; if(((col>>u)&1)==((col>>v)&1)) ok=false; } tc+=ok; }
            TC[n]+=tc; if(tc) BIP[n]++; if(tc && n>0 && comps==1) CB[n]++;
            if(!cyc){ FOR[n]++; for(int k=0;k<=n;k++){ if(comps!=k) continue; set<int> rs; for(int i=0;i<k;i++) rs.insert(fnd(par,i)); if((int)rs.size()==k) FWR[n][k]++; } }
        }
        ll pw=1; for(int i=0;i<e;i++) pw*=3; for(ll code=0;code<pw;code++){ ll c=code; vector<vector<int>> adj(n); for(int t=0;t<e;t++){ int d=c%3; c/=3; if(d==1) adj[E[t].first].push_back(E[t].second); if(d==2) adj[E[t].second].push_back(E[t].first);} 
            vector<int> indeg(n,0); for(int u=0;u<n;u++) for(int v:adj[u]) indeg[v]++; queue<int> q; for(int u=0;u<n;u++) if(!indeg[u]) q.push(u); int seen=0; while(!q.empty()){int u=q.front();q.pop();seen++; for(int v:adj[u]) if(!--indeg[v]) q.push(v);} DAG[n]+=(seen==n); }
    }
    // rooted forests via parent arrays (n<=6)
    const int R=6; vector<vector<ll>> RF(R+1,vector<ll>(R+2,0)); vector<ll> RT(R+1,0);
    for(int n=0;n<=R;n++){ ll tot=1; for(int i=0;i<n;i++) tot*=(n+1); for(ll code=0;code<tot;code++){ vector<int> par(n); ll c=code; for(int i=0;i<n;i++) par[i]=c%(n+1)-1, c/=(n+1); // -1 = root
            bool ok=true; int roots=0; for(int i=0;i<n&&ok;i++){ if(par[i]==i) ok=false; int x=i,steps=0; while(x!=-1&&steps<=n) x=par[x],steps++; if(x!=-1) ok=false; if(par[i]==-1) roots++; }
            if(ok){ RF[n][roots]++; } } RT[n]=RF[n][1]; }
    vector<ll> mods={1000000007,998244353,7,11,13};
    for(ll mod:mods){ int N= mod==7?6: mod==11?10: 12; Graph_Counting gc(N,mod); auto chk=[&](ll g,ll w,const char*s,int n,ll k){ cases++; w%=mod; if(g!=w){fails++; if(fails<20) printf("%s mod=%lld n=%d k=%lld got %lld want %lld\n",s,mod,n,k,g,w);} };
        for(int n=0;n<=min(N,B);n++){ chk(gc.graphs[n],G[n],"graphs",n,0); chk(gc.connected[n],CON[n],"conn",n,0); chk(gc.even_graphs[n],EV[n],"even",n,0); chk(gc.dag[n],DAG[n],"dag",n,0);
            chk(gc.two_colored[n],TC[n],"2col",n,0); chk(gc.bipartite[n],BIP[n],"bip",n,0); chk(gc.connected_bipartite[n],CB[n],"cbip",n,0); chk(gc.forests[n],FOR[n],"for",n,0);
            chk(gc.trees(n), n==0?1:CON[n]&&true? (ll)FWR[n][1]*0+ (n==0?1:FWR[n][1]) : 0, "trees",n,0);
            for(int k=0;k<=n+1;k++) chk(gc.forests_with_roots(n,k), k<=n? FWR[n][k]:0, "fwr",n,k); }
        for(int n=0;n<=min(N,R);n++){ chk(gc.rooted_trees(n),RT[n],"rtree",n,0); ll s=0; for(int k=0;k<=n;k++) s+=RF[n][k]; chk(gc.rooted_forests(n),s,"rfor",n,0);
            for(int k=-1;k<=n+1;k++) chk(gc.rooted_forests_k(n,k), (k>=0&&k<=n)?RF[n][k]:0, "rfk",n,k); }
        // OEIS checks for larger n (mod 1e9+7 only)
        if(mod==1000000007){ ll con[]={1,1,1,4,38,728,26704,1866256}; ll dag[]={1,1,3,25,543,29281,3781503}; ll bip[]={1,1,2,7,41,376,5177,103237}; ll forr[]={1,1,2,7,38,291,2932,36961};
            for(int n=0;n<8;n++){ if(n) chk(gc.connected[n],con[n],"conO",n,0); chk(gc.bipartite[n],bip[n],"bipO",n,0); chk(gc.forests[n],forr[n],"forO",n,0);} for(int n=0;n<7;n++) chk(gc.dag[n],dag[n],"dagO",n,0); }
    }
    Graph_Counting g0(0,2); cases++; if(g0.graphs[0]!=1||g0.dag[0]!=1) fails++;
    printf("GC cases=%lld fails=%lld\n",cases,fails); }
