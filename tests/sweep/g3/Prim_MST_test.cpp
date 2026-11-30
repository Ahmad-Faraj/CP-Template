#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Prim_MST.cpp"
mt19937 rng(4);
int R(int a,int b){return rng()%(b-a+1)+a;}
struct DSU{vector<int>p;DSU(int n):p(n+1){iota(p.begin(),p.end(),0);}int f(int x){return p[x]==x?x:p[x]=f(p[x]);}bool u(int a,int b){a=f(a);b=f(b);if(a==b)return 0;p[a]=b;return 1;}};
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        int n=R(1,8), m=R(0,14); int lim=it%4==0?1000000000000LL:5;
        vector<array<int,3>> E; Prim_MST p(n);
        vector<vector<int>> M(n+1,vector<int>(n+1,Prim_MST::INF));
        for(int i=0;i<m;i++){int u=R(1,n),v=R(1,n),w=R(-lim,lim);E.push_back({w,u,v});p.add_edge(u,v,w); if(u!=v){M[u][v]=M[v][u]=min(M[u][v],w);}}
        auto S=E; sort(S.begin(),S.end()); DSU d(n); int tot=0,comps=n;
        for(auto&e:S) if(d.u(e[1],e[2])) tot+=e[0],comps--;
        for(int mode=0;mode<2;mode++){
            int c = mode==0? p.build() : p.build_dense([&](int u,int v){return M[u][v];});
            bool bad = c!=tot || p.component_count()!=comps || p.is_spanning()!=(comps<=1);
            auto ed=p.edges(); DSU d2(n); int s=0;
            if((int)ed.size()!=n-comps) bad=true;
            for(auto&e:ed){ if(!d2.u(e[0],e[1])) bad=true; s+=e[2]; if(M[e[0]][e[1]]>e[2]) bad=true; /* edge must exist with weight <= ... */ 
                bool ex=false; for(auto&x:E) if(((x[1]==e[0]&&x[2]==e[1])||(x[1]==e[1]&&x[2]==e[0]))&&x[0]==e[2]) ex=true; if(!ex) bad=true; }
            if(s!=tot) bad=true;
            if(bad){printf("FAIL mode %lld n=%lld got %lld exp %lld comps %d/%lld\n",mode,n,c,tot,p.component_count(),comps);for(auto&e:E)printf("%lld %lld %lld\n",e[1],e[2],e[0]);return 1;}
        }
        cases++;
    }
    printf("OK %lld\n",cases);
}
