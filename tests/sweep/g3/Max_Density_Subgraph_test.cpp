#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Max_Density_Subgraph.cpp"
mt19937 rng(1);
int R(int a,int b){return rng()%(b-a+1)+a;}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        int n=R(1,7), m=R(0,10); bool loops=it%3==0; if(it>10000){n=R(1,4);m=R(1,4);loops=1;}
        vector<array<int,3>> E;
        Max_Density_Subgraph g(n);
        for(int i=0;i<m;i++){int u=R(1,n),v=R(1,n); if(u==v&&!loops) continue; int w=R(0,4); if(it%2) w=1; if(it>10000&&u==v) w=R(0,30); E.push_back({u,v,w}); g.add_edge(u,v,w);}
        auto [p,q]=g.solve();
        // brute
        int bp=0,bq=1;
        for(int mask=1;mask<(1<<n);mask++){
            int w=0,c=__builtin_popcountll(mask);
            for(auto&e:E) if((mask>>(e[0]-1)&1)&&(mask>>(e[1]-1)&1)) w+=e[2];
            if(w*bq>bp*c) bp=w,bq=c;
        }
        int gg=__gcd(bp,bq); bp/=gg,bq/=gg;
        // check nodes
        int w=0; set<int> S(g.nodes.begin(),g.nodes.end());
        for(auto&e:E) if(S.count(e[0])&&S.count(e[1])) w+=e[2];
        bool okn = !g.nodes.empty() && w*bq==bp*(int)g.nodes.size();
        if(p!=bp||q!=bq||!okn){
            printf("FAIL n=%lld got %lld/%lld exp %lld/%lld nodes ok=%d\n",n,p,q,bp,bq,okn);
            for(auto&e:E) printf("%lld %lld %lld\n",e[0],e[1],e[2]);
            return 1;
        }
        cases++;
    }
    printf("OK %lld\n",cases);
}
