#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Binomial_Sums.cpp"
mt19937_64 rng(4);
// exact C(n,i) mod p via Lucas for prime p, or via pascal for small n
ll Cmod(ll n, ll r, ll p){ // Lucas, p prime small or big; n up to 1e18
    if(r<0||r>n) return 0; ll res=1%p;
    while(n||r){ ll a=n%p,b=r%p; if(b>a) return 0; // C(a,b) mod p
        ll num=1,den=1; for(ll i=0;i<b;i++){ num=(__int128)num*((a-i)%p)%p; den=(__int128)den*((i+1)%p)%p; }
        ll inv=1,bb=den,e=p-2; for(;e;e>>=1,bb=(__int128)bb*bb%p) if(e&1) inv=(__int128)inv*bb%p;
        res=(__int128)res*num%p*inv%p; n/=p; r/=p; }
    return res; }
signed main(){
    using BS=Binomial_Sums; long long cases=0,fails=0;
    // by_residue: brute with pascal for n <= 60, any mod
    vector<vector<unsigned long long>> dummy;
    for(int it=0;it<3000;it++){
        ll n=rng()%40, k=rng()%8+1, mod=vector<ll>{1,2,3,4,6,10,1000000007,2147483647,12}[rng()%9];
        vector<ll> row(n+1); row[0]=1%mod; for(ll i=1;i<=n;i++){ for(ll j=i;j>=1;j--) row[j]=( (j<=i-1?row[j]:0) + row[j-1])%mod; }
        // rebuild row properly
        vector<vector<ll>> P(n+1); for(ll a=0;a<=n;a++){ P[a].assign(a+1,1%mod); for(ll b=1;b<a;b++) P[a][b]=(P[a-1][b-1]+P[a-1][b])%mod; }
        vector<ll> w(k,0); for(ll i=0;i<=n;i++) w[i%k]=(w[i%k]+P[n][i])%mod;
        auto got=BS::by_residue(n,k,mod); cases++; if(got!=w){ fails++; if(fails<5) printf("by_residue n=%lld k=%lld mod=%lld\n",n,k,mod);} }
    // by_residue huge n vs Lucas-free identity check: sum over residues = 2^n mod
    for(int it=0;it<200;it++){ ll n=rng()%(ll)1e18, k=rng()%5+1, mod=1000000007; auto g=BS::by_residue(n,k,mod); ll s=0; for(ll x:g) s=(s+x)%mod; cases++; if(s!=BS::power(2,n,mod)) fails++; }
    // prefix / row / alt_prefix with prime p, k < p
    vector<ll> ps={2,3,5,7,13,1000000007,998244353};
    for(int it=0;it<20000;it++){
        ll p=ps[rng()%ps.size()]; ll n=rng()%30; if(it%4==0) n=rng()%(ll)1e18; if(it%9==0) n=rng()%(3*p+3);
        ll k=(ll)(rng()%min<ll>(p,35))-(rng()%6==0?1:0); if(it%13==0) k=p-1>1000?999:p-1;
        if(k>=p) continue;
        // row
        if(k>=0){ auto r=BS::row(n,k,p); for(ll i=0;i<=k;i++){ cases++; if(r[i]!=Cmod(n,i,p)){fails++; if(fails<20) printf("row n=%lld k=%lld p=%lld i=%lld got %lld want %lld\n",n,k,p,i,r[i],Cmod(n,i,p));} } }
        ll s=0,a=0; for(ll i=0;i<=k && i<=n;i++){ s=(s+Cmod(n,i,p))%p; a=(a+((i&1)?p-Cmod(n,i,p):Cmod(n,i,p)))%p; }
        cases++; ll g=BS::prefix(n,k,p); if(g!=s){fails++; if(fails<20) printf("prefix n=%lld k=%lld p=%lld got %lld want %lld\n",n,k,p,g,s);} 
        if(k<=n || n<1000){ cases++; ll g2=BS::alt_prefix(n,k,p); if(g2!=a){fails++; if(fails<20) printf("alt n=%lld k=%lld p=%lld got %lld want %lld\n",n,k,p,g2,a);} }
    }
    // k > n big: alt_prefix should not allocate k
    printf("BS cases=%lld fails=%lld\n",cases,fails);
}
