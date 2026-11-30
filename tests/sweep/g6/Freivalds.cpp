#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Freivalds.cpp"
mt19937_64 rng(13);
typedef vector<vector<ll>> M;
signed main(){ long long cases=0,fails=0,fp=0;
    for(int it=0;it<20000;it++){ int n=rng()%5, k=rng()%5, m=rng()%5+ (it%4==0?0:1); ll V=rng()%2? 3 : 1000000000;
        if(it%10==0) V=(1LL<<29);
        M A(n,vector<ll>(k)),B(k,vector<ll>(m)),C(n,vector<ll>(m,0));
        for(auto&r:A) for(auto&x:r) x=(ll)(rng()%(2*V+1))-V; for(auto&r:B) for(auto&x:r) x=(ll)(rng()%(2*V+1))-V;
        for(int i=0;i<n;i++) for(int j=0;j<m;j++) for(int t=0;t<k;t++) C[i][j]+=A[i][t]*B[t][j];
        ll p = (it%3==0)? 998244353 : (1LL<<61)-1;
        cases++; if(n>0 && !Freivalds::check(A,B,C,p)) { fails++; if(fails<5) printf("false neg n=%d k=%d m=%d\n",n,k,m);} 
        if(n&&m){ M D=C; D[rng()%n][rng()%m]+= (rng()%2? 1 : -(ll)(rng()%5+1)); cases++; if(Freivalds::check(A,B,D,p)) fp++; }
        // wrong shapes
        if(n&&m&&k){ M E=C; E[0].push_back(0); cases++; if(Freivalds::check(A,B,E,p)) fails++; }
        if(n){ M E=C; E.pop_back(); cases++; if(Freivalds::check(A,B,E,p) && !(n==1 && m==0)) {fails++; if(fails<10) printf("shape2 n=%d k=%d m=%d\n",n,k,m);} }
        // small p: equality mod p
        if(n&&m){ M D=C; D[0][0]+=7; cases++; if(!Freivalds::check(A,B,D,7)) { fails++; if(fails<10) printf("mod7 n=%d k=%d m=%d\n",n,k,m);}  }
    }
    printf("Freivalds cases=%lld fails=%lld false_pos=%lld\n",cases,fails,fp); }
