#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/FWHT.cpp"
mt19937_64 rng(14);
signed main(){ long long cases=0,fails=0; vector<ll> mods={0,0,3,5,998244353,1000000007,2};
    for(int it=0;it<20000;it++){ ll mod=mods[rng()%mods.size()]; char op="^|&"[rng()%3]; if(mod==2 && op=='^') op='|';
        int na=rng()%10, nb=rng()%10; ll V= rng()%2?3:1000000; vector<ll> a(na),b(nb); for(auto&x:a) x=(ll)(rng()%(2*V+1))-V; for(auto&x:b) x=(ll)(rng()%(2*V+1))-V;
        size_t n=1; while(n<max(a.size(),b.size())) n<<=1; vector<__int128> w(n,0);
        for(int i=0;i<na;i++) for(int j=0;j<nb;j++){ int t= op=='^'? (i^j) : op=='|' ? (i|j) : (i&j); w[t]+=(__int128)a[i]*b[j]; }
        auto g=fwht_convolution(a,b,op,mod); cases++; bool ok=g.size()==n;
        for(size_t i=0;i<n&&ok;i++){ __int128 v=w[i]; if(mod){ v%=mod; if(v<0) v+=mod; } if((__int128)g[i]!=v) ok=false; }
        if(!ok){ fails++; if(fails<10) printf("FAIL op=%c mod=%lld na=%d nb=%d\n",op,mod,na,nb);} 
        // manual roundtrip
        vector<ll> c(n); for(auto&x:c) x= mod? rng()%mod : (ll)(rng()%21)-10; auto d=c; fwht(d,op,false,mod); fwht(d,op,true,mod); cases++; if(d!=c){fails++; if(fails<10) printf("RT op=%c mod=%lld n=%zu\n",op,mod,n);} }
    // empty
    auto e=fwht_convolution({},{},'^',0); cases++; if(e.size()!=1||e[0]!=0) fails++;
    printf("FWHT cases=%lld fails=%lld\n",cases,fails); }
