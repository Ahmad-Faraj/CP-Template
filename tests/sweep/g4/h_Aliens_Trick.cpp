#include "pre.h"
#include "05_DP/Aliens_Trick.cpp"
mt19937_64 rng(1);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<3000;it++){
        int n=R(1,8); vector<ll>a(n); for(auto&x:a)x=R(-5,5);
        // problem 1: pick exactly k elements, min sum
        vector<ll>s=a; sort(s.begin(),s.end());
        for(int k=0;k<=n;k++){
            auto f=[&](ll lam)->pair<ll,ll>{ll v=0,c=0;for(ll x:a) if(x+lam<0)v+=x+lam,c++;return {v,c};};
            ll got=aliens_trick(k,-11,11,f);
            ll exp=0; for(int i=0;i<k;i++)exp+=s[i];
            if(got!=exp){printf("P1 FAIL n=%lld k=%lld got %lld exp %lld\n",n,k,got,exp);return 1;}
            // at most k
            ll got2=aliens_trick(k,0,11,f); ll e2=0,best=0; for(int i=0;i<k;i++){e2+=s[i];best=min(best,e2);}
            if(got2!=best){printf("P1 atmost FAIL\n");return 1;}
            cases++;
        }
        // problem 2: split into exactly k nonempty segments, cost sum of (seg sum)^2, a >= 0
        vector<ll>b(n); for(auto&x:b)x=R(0,4);
        vector<ll>pre(n+1,0); for(int i=0;i<n;i++)pre[i+1]=pre[i]+b[i];
        auto sq=[&](int l,int r){ll t=pre[r]-pre[l];return t*t;};
        // brute dp[j][i]
        const ll INF=1e18; vector<vector<ll>>D(n+1,vector<ll>(n+1,INF)); D[0][0]=0;
        for(int j=1;j<=n;j++)for(int i=1;i<=n;i++)for(int p=0;p<i;p++)if(D[j-1][p]<INF)D[j][i]=min(D[j][i],D[j-1][p]+sq(p,i));
        auto f=[&](ll lam)->pair<ll,ll>{vector<pair<ll,ll>>d(n+1,{INF,0});d[0]={0,0};
            for(int i=1;i<=n;i++)for(int p=0;p<i;p++){pair<ll,ll>c={d[p].first+sq(p,i)+lam,d[p].second+1};d[i]=min(d[i],c);}return d[n];};
        for(int k=1;k<=n;k++){
            ll got=aliens_trick(k,-1000,1000,f);
            if(got!=D[k][n]){printf("P2 FAIL n=%lld k=%lld got %lld exp %lld\n",n,k,got,D[k][n]);for(ll x:b)printf("%lld ",x);puts("");return 1;}
            cases++;
        }
    }
    printf("Aliens_Trick OK %lld cases\n",cases);
}
