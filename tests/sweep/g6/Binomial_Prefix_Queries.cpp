#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Binomial_Prefix_Queries.cpp"
mt19937_64 rng(3);
bool isp(ll x){ if(x<2) return 0; for(ll d=2;d*d<=x;d++) if(x%d==0) return 0; return 1; }
signed main(){
    long long cases=0, fails=0;
    for(int it=0;it<4000;it++){
        int N=rng()%10; if(it%50==0) N=200;
        vector<ll> mods; ll p=N+2; while(!isp(p)) p++; mods={p, 1000000007, 998244353}; // mod = N+1 is out of scope
        ll mod=mods[rng()%mods.size()];
        vector<vector<ll>> C(N+1, vector<ll>(N+1,0));
        for(int n=0;n<=N;n++){ C[n][0]=1%mod; for(int k=1;k<=n;k++) C[n][k]=(C[n-1][k-1]+(k<n?C[n-1][k]:0))%mod; }
        Binomial_Prefix_Queries bq(N,mod);
        int q=rng()%12; if(it%50==0) q=500;
        vector<ll> want;
        for(int j=0;j<q;j++){ ll n=rng()%(N+1), k=(ll)(rng()%(N+6))-2; if(rng()%5==0) k=1000000000000LL; bq.add_query(n,k);
            ll s=0; for(ll i=0;i<=min(k,n);i++) s=(s+C[n][i])%mod; want.push_back(s); }
        auto ans=bq.solve();
        assert(ans.size()==want.size());
        for(int j=0;j<q;j++){ cases++; if(ans[j]!=want[j]){ fails++; if(fails<5) printf("FAIL N=%d mod=%lld q#%d got %lld want %lld\n",N,mod,j,ans[j],want[j]); } }
        for(int n=0;n<=N;n++) for(int r=-1;r<=n+1;r++){ ll w=(r<0||r>n)?0:C[n][r]; if(bq.ncr(n,r)!=w){ fails++; if(fails<10) printf("NCR FAIL N=%d mod=%lld n=%d r=%d\n",N,mod,n,r);} }
    }
    printf("BPQ cases=%lld fails=%lld\n",cases,fails);
}
