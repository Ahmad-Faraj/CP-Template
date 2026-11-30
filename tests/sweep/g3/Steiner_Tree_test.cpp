#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Steiner_Tree.cpp"
mt19937 rng(7);
int R(int a,int b){return rng()%(b-a+1)+a;}
struct DSU{vector<int>p;DSU(int n):p(n+1){iota(p.begin(),p.end(),0);}int f(int x){return p[x]==x?x:p[x]=f(p[x]);}void u(int a,int b){p[f(a)]=f(b);}};
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        int n=R(1,7), m=R(0,10); int lim=it%4==0?1000000000000LL:5;
        vector<array<int,3>> E; Steiner_Tree st(n);
        for(int i=0;i<m;i++){int u=R(1,n),v=R(1,n),w=R(0,lim);E.push_back({u,v,w});st.add_edge(u,v,w);}
        int k=R(0,min(n+1,5LL)); vector<int32_t> T; vector<int> TT;
        for(int i=0;i<k;i++){int x=R(1,n);TT.push_back(x);}
        int c=st.solve(vector<int>(TT.begin(),TT.end()));
        int best=Steiner_Tree::INF;
        set<int> ts(TT.begin(),TT.end());
        if(ts.size()<=1) best=0;
        else for(int mask=0;mask<(1<<m);mask++){DSU d(n);int s=0;for(int i=0;i<m;i++)if(mask>>i&1)d.u(E[i][0],E[i][1]),s+=E[i][2];
            bool ok=true;for(int x:ts) if(d.f(x)!=d.f(*ts.begin())) ok=false; if(ok) best=min(best,s);}
        if(c!=best){printf("FAIL got %lld exp %lld\n",c,best);return 1;}
        cases++;
    }
    printf("OK %lld\n",cases);
}
