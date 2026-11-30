#include "pre.h"
#include "05_DP/Bounded_Knapsack.cpp"
mt19937_64 rng(2);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<5000;it++){
        int n=R(0,5); ll W=R(0,12);
        vector<ll>v(n),w(n),c(n);
        for(int i=0;i<n;i++){v[i]=R(0,6);w[i]=R(1,6);c[i]=R(0,1)?R(0,4):(R(0,1)?1000000000LL:0);}
        for(int ex=0;ex<2;ex++){
            // brute: dp over items with every count
            vector<ll>d(W+1,ex?BK_NEG:0); d[0]=0;
            for(int i=0;i<n;i++){vector<ll>nd=d; for(ll j=0;j<=W;j++) if(d[j]!=BK_NEG) for(ll t=1;t<=c[i]&&j+t*w[i]<=W;t++) nd[j+t*w[i]]=max(nd[j+t*w[i]],d[j]+t*v[i]); d=nd;}
            auto a=bounded_knapsack(v,w,c,W,ex), b=bounded_knapsack_split(v,w,c,W,ex);
            if(a!=d||b!=d){printf("FAIL ex=%lld W=%lld n=%lld\n",ex,W,n);for(int i=0;i<n;i++)printf("(%lld %lld %lld) ",v[i],w[i],c[i]);puts("");
              for(ll x:d)printf("%lld ",x);puts("");for(ll x:a)printf("%lld ",x);puts("");for(ll x:b)printf("%lld ",x);puts("");return 1;}
            cases++;
        }
    }
    printf("Bounded_Knapsack OK %lld cases\n",cases);
}
