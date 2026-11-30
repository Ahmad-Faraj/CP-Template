#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Minimum_Diameter_Spanning_Tree.cpp"
mt19937 rng(3);
int R(int a,int b){return rng()%(b-a+1)+a;}
const int INFD=LLONG_MAX/8;
int treeDiam(int n, vector<array<int,3>>&te){ // returns diameter or -1 if not spanning tree
    vector<vector<int>> d(n+1,vector<int>(n+1,INFD));
    for(int i=1;i<=n;i++) d[i][i]=0;
    for(auto&e:te){ if(e[0]==e[1]) return -1; d[e[0]][e[1]]=min(d[e[0]][e[1]],e[2]); d[e[1]][e[0]]=d[e[0]][e[1]];}
    for(int k=1;k<=n;k++)for(int i=1;i<=n;i++)for(int j=1;j<=n;j++) if(d[i][k]<INFD&&d[k][j]<INFD) d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
    // connectivity + n-1 edges + no cycle (DSU)
    vector<int> p(n+1); iota(p.begin(),p.end(),0);
    function<int(int)> f=[&](int x){return p[x]==x?x:p[x]=f(p[x]);};
    for(auto&e:te){int a=f(e[0]),b=f(e[1]); if(a==b) return -1; p[a]=b;}
    if((int)te.size()!=n-1) return -1;
    int D=0; for(int i=1;i<=n;i++)for(int j=1;j<=n;j++) D=max(D,d[i][j]); return D;
}
signed main(){
    int cases=0;
    for(int it=0;it<6000;it++){
        int n=R(1,6), m=R(0,9); int lim=it%5==0?1000000000LL:4;
        vector<array<int,3>> E; Minimum_Diameter_Spanning_Tree g(n);
        for(int i=0;i<m;i++){int u=R(1,n),v=R(1,n),w=R(0,lim);E.push_back({u,v,w});g.add_edge(u,v,w);}
        int D=g.solve();
        int best=-1;
        for(int mask=0;mask<(1<<m);mask++){ if(__builtin_popcountll(mask)!=n-1) continue;
            vector<array<int,3>> te; for(int i=0;i<m;i++) if(mask>>i&1) te.push_back(E[i]);
            int d=treeDiam(n,te); if(d>=0&&(best<0||d<best)) best=d;}
        bool bad=D!=best;
        if(!bad&&D>=0){
            vector<array<int,3>> te; set<int> ids;
            if(g.tree.size()!=g.tree_id.size()) bad=true;
            for(size_t i=0;i<g.tree.size()&&!bad;i++){auto e=E[g.tree_id[i]]; auto [a,b]=g.tree[i];
                if(!((e[0]==a&&e[1]==b)||(e[0]==b&&e[1]==a))) bad=true; te.push_back(e); ids.insert(g.tree_id[i]);}
            if(!bad && treeDiam(n,te)!=D) bad=true;
            if(g.ecc2!=D) bad=true;
        }
        if(bad){printf("FAIL n=%lld m=%lld got %lld exp %lld\n",n,m,D,best);for(auto&e:E)printf("%lld %lld %lld\n",e[0],e[1],e[2]);
            for(size_t i=0;i<g.tree.size();i++)printf(" t %d %d id %d\n",g.tree[i].first,g.tree[i].second,g.tree_id[i]);return 1;}
        cases++;
    }
    printf("OK %lld\n",cases);
}
