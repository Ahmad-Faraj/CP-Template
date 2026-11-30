#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Min_Mean_Cycle.cpp"
mt19937 rng(2);
int R(int a,int b){return rng()%(b-a+1)+a;}
int n; vector<vector<int>> W; // min weight u->v, INF none
const int INFW=LLONG_MAX/8;
int bn,bd; bool found;
vector<int> vis;
void dfs(int s,int u,int sum,int len){
    if(W[u][s]<INFW){int a=sum+W[u][s],b=len+1; if(!found||a*bd<bn*b) bn=a,bd=b,found=true;}
    for(int v=s+1;v<=n;v++) if(!vis[v]&&W[u][v]<INFW){vis[v]=1;dfs(s,v,sum+W[u][v],len+1);vis[v]=0;}
}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        n=R(1,6); int m=R(0,12); int lim=it%4==0?1000000000LL:5;
        Min_Mean_Cycle g(n); W.assign(n+1,vector<int>(n+1,INFW));
        for(int i=0;i<m;i++){int u=R(1,n),v=R(1,n),w=R(-lim,lim); g.add_edge(u,v,w); W[u][v]=min(W[u][v],w);}
        auto [p,q]=g.solve();
        found=false; vis.assign(n+1,0);
        for(int s=1;s<=n;s++){vis[s]=1;dfs(s,s,0,0);vis[s]=0;}
        bool bad=false;
        if(found!=g.has_cycle) bad=true;
        if(found){
            int gg=__gcd(llabs(bn),bd); bn/=gg,bd/=gg;
            if(p!=bn||q!=bd) bad=true;
            auto&c=g.cycle; int k=c.size(), sum=0;
            if(k==0) bad=true; else for(int i=0;i<k;i++){int w=W[c[i]][c[(i+1)%k]]; if(w>=INFW){bad=true;break;} sum+=w;}
            if(!bad && sum*bd!=bn*k) bad=true;
        }
        if(bad){printf("FAIL n=%lld got %lld/%lld hc=%d exp %lld/%lld f=%d\n",n,p,q,g.has_cycle,bn,bd,found);return 1;}
        cases++;
    }
    printf("OK %lld\n",cases);
}
