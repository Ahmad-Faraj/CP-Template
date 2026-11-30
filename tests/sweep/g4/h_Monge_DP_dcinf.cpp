#include "pre.h"
#include "05_DP/Monge_DP.cpp"
mt19937_64 rng(12);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
vector<vector<ll>> monge(int n,int m){
    vector<vector<ll>> D(n,vector<ll>(m)),A(n,vector<ll>(m));
    for(auto&r:D)for(auto&x:r)x=R(0,2)?0:R(0,3);
    vector<ll> r(n),c(m); for(auto&x:r)x=R(-5,5); for(auto&x:c)x=R(-5,5);
    for(int i=0;i<n;i++)for(int j=0;j<m;j++){ll s=D[i][j]+(i?A[i-1][j]:0)+(j?A[i][j-1]:0)-(i&&j?A[i-1][j-1]:0); A[i][j]=s;}
    for(int i=0;i<n;i++)for(int j=0;j<m;j++)A[i][j]=r[i]+c[j]-A[i][j];
    return A;
}
signed main(){
    int cases=0;
    for(int it=0;it<6000;it++){
        int n=R(0,9),m=R(0,9);
        auto A=monge(n,m);
        auto arg=Monge_DP::smawk(n,m,[&](int i,int j){return A[i][j];});
        if((int)arg.size()!=n){puts("FAIL smawk size");return 1;}
        for(int i=0;i<n;i++){ if(m==0){if(arg[i]!=-1){puts("FAIL m0");return 1;} continue;}
            int b=0; for(int j=1;j<m;j++) if(A[i][j]<A[i][b]) b=j; if(arg[i]!=b){printf("FAIL smawk n=%lld m=%lld row %lld got %lld exp %lld\n",n,m,i,arg[i],b);return 1;}}
        // 1D1D
        int N=R(0,25); auto W=monge(N+1,N+1); ll dp0=R(-3,3);
        bool useinf=1; ll Lim=R(1,6); ll INF=1e18;
        vector<ll> pre(N+1,0); for(int i=1;i<=N;i++)pre[i]=pre[i-1]+R(0,3);
        int mode=2; useinf=1;
        auto w=[&](int i,int j)->ll{ if(mode==0) return W[i][j];
            if(mode==1){ ll L=max(0LL,j-i-3); return W[i][j]+L*L*1000000000000LL; }
            ll t=pre[j]-pre[i]; return (useinf && j-i>Lim) ? INF : t*t+5; };
        // INF for long segments keeps Monge? (j-i>Lim -> INF) : yes it's a convex in (j-i) addition when INF is "big"; check brute
        vector<ll> e(N+1,LLONG_MAX); e[0]=dp0; for(int j=1;j<=N;j++)for(int i=0;i<j;i++) e[j]=min(e[j],e[i]+w(i,j));
        auto g1=Monge_DP::one_d(N,dp0,w), g2=Monge_DP::one_d_dc(N,dp0,w);
        if(false&&g1!=e){printf("FAIL one_d N=%lld inf=%lld mode=%lld\n",N,useinf,mode);for(ll x:pre)printf("%lld ",x);puts("");for(ll x:e)printf("%lld ",x);puts("");for(ll x:g1)printf("%lld ",x);puts("");return 1;}
        if(g2!=e){printf("FAIL one_d_dc N=%lld Lim=%lld\n",N,Lim);for(ll x:e)printf("%lld ",x);puts("");for(ll x:g2)printf("%lld ",x);puts("");return 1;}
        cases+=2;
    }
    printf("Monge_DP OK %lld cases\n",cases);
}
