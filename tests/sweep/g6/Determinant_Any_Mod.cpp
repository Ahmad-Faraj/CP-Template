#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Determinant_Any_Mod.cpp"
mt19937_64 rng(6);
ll brute(const vector<vector<ll>>&a, ll m){ int n=a.size(); vector<int> perm(n); iota(perm.begin(),perm.end(),0); __int128 s=0;
    do{ int inv=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(perm[i]>perm[j]) inv++;
        __int128 c=1%m; for(int i=0;i<n;i++){ __int128 v=((__int128)a[i][perm[i]]%m+m)%m; c=c*v%m; }
        s=(s+(inv&1? (m-c)%m : c))%m; }while(next_permutation(perm.begin(),perm.end()));
    return (ll)s; }
long double brute_real(const vector<vector<ll>>&a){ int n=a.size(); vector<int> perm(n); iota(perm.begin(),perm.end(),0); long double s=0;
    do{ int inv=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(perm[i]>perm[j]) inv++; long double c=1; for(int i=0;i<n;i++) c*=a[i][perm[i]]; s+= (inv&1)?-c:c; }while(next_permutation(perm.begin(),perm.end())); return s; }
signed main(){ long long cases=0,fails=0; vector<ll> ms={1,2,3,4,6,8,12,30,36,1000000007,998244353,1000000000000000000LL,4000000000000000000LL,3999999999999999989LL,(1LL<<62)};
    for(int it=0;it<8000;it++){ ll m=ms[rng()%ms.size()]; if(it%3==0) m=rng()%50+1; int n=rng()%7; int V=rng()%5+1; int mode=rng()%5;
        vector<vector<ll>> a(n,vector<ll>(n));
        for(auto&r:a) for(auto&x:r){ x=(ll)(rng()%(2*V+1))-V; if(mode==1) x=(ll)rng(); if(mode==2) x=(rng()%2)?x:0; }
        if(mode==3&&n>1) a[n-1]=a[0];
        auto got=Determinant_Any_Mod::det_mod(a,m); auto w=brute(a,m); cases++;
        if(got!=w){ fails++; if(fails<5) printf("FAIL n=%d m=%lld got %lld want %lld\n",n,m,got,w);} 
        if(mode!=1){ vector<vector<long double>> b(n,vector<long double>(n)); for(int i=0;i<n;i++) for(int j=0;j<n;j++) b[i][j]=a[i][j];
            long double r=Determinant_Any_Mod::det_real(b), wr=brute_real(a); cases++; if(fabsl(r-wr)>1e-6L*max(1.0L,fabsl(wr))){ fails++; if(fails<10) printf("REAL FAIL n=%d got %Lf want %Lf\n",n,r,wr);} }
    }
    printf("DAM cases=%lld fails=%lld\n",cases,fails); }
