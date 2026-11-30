#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Replacement_Paths.cpp"
mt19937 rng(5);
int R(int a,int b){return rng()%(b-a+1)+a;}
int n; vector<array<int,3>> E;
int sp(int s,int t,int skip,int nw){
    vector<int> d(n+1,LLONG_MAX/4); d[s]=0;
    for(int r=0;r<=n;r++) for(int i=0;i<(int)E.size();i++){ if(i==skip&&nw<0) continue; int w=i==skip?nw:E[i][2];
        int u=E[i][0],v=E[i][1]; if(d[u]+w<d[v]) d[v]=d[u]+w; if(d[v]+w<d[u]) d[u]=d[v]+w;}
    return d[t]>=LLONG_MAX/4?-1:d[t];
}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        n=R(1,7); int m=R(0,12); int lim=it%4==0?1000000000000LL:4;
        E.clear(); Replacement_Paths g(n);
        for(int i=0;i<m;i++){int u=R(1,n),v=R(1,n),w=R(1,lim);E.push_back({u,v,w});g.add_edge(u,v,w);}
        int s=R(1,n),t=R(1,n);
        auto r=g.solve(s,t);
        bool bad=(int)r.size()!=m;
        for(int i=0;i<m&&!bad;i++){ if(r[i]!=sp(s,t,i,-1)) {bad=true;printf("edge %lld got %lld exp %lld\n",i,r[i],sp(s,t,i,-1));}
            int x=R(1,lim); if(g.with_weight(i,x)!=sp(s,t,i,x)) {bad=true; printf("ww edge %lld x %lld got %lld exp %lld\n",i,x,g.with_weight(i,x),sp(s,t,i,x));}}
        if(bad){printf("FAIL n=%lld s=%lld t=%lld\n",n,s,t);for(auto&e:E)printf("%lld %lld %lld\n",e[0],e[1],e[2]);return 1;}
        cases++;
    }
    printf("OK %lld\n",cases);
}
