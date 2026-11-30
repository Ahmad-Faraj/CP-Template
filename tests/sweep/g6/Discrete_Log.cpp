#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Discrete_Log.cpp"
mt19937_64 rng(7);
ll md(ll x,ll m){return (x%m+m)%m;}
ll brute(ll a,ll b,ll m,ll k,ll start){ a=md(a,m); b=md(b,m); ll cur=md(k,m)%m; // k*a^x
    for(ll x=0;x<=2*m+70;x++){ if(x>=start && cur==b) return x; cur=(__int128)cur*a%m; } return -1; }
signed main(){ long long cases=0,fails=0;
    auto chk=[&](ll got,ll want,const char*w,ll a,ll b,ll m,ll k){ cases++; if(got!=want){ fails++; if(fails<15) printf("%s a=%lld b=%lld m=%lld k=%lld got %lld want %lld\n",w,a,b,m,k,got,want);} };
    for(ll m=1;m<=60;m++) for(ll a=-3;a<=m+2;a++) for(ll b=-2;b<=m+1;b++){
        chk(discrete_log(a,b,m),brute(a,b,m,1,0),"dl",a,b,m,1);
        chk(discrete_log_positive(a,b,m),brute(a,b,m,1,1),"dlp",a,b,m,1);
        ll k=(ll)(rng()%(m+3))-1; chk(discrete_log_with_k(a,b,m,k),brute(a,b,m,k,0),"dlk",a,b,m,k);
    }
    for(int it=0;it<3000;it++){ ll m=rng()%100000+1; if(it%3==0){ ll p2=1; while(p2*2<=m) p2*=2; m=p2*(rng()%3+1);} ll a=rng()%m,b=rng()%m; if(it%4==0) b=1; if(it%5==0){ ll x=rng()%40; b=1; for(int i=0;i<x;i++) b=(__int128)b*a%m; }
        chk(discrete_log(a,b,m),brute(a,b,m,1,0),"dlR",a,b,m,1); chk(discrete_log_positive(a,b,m),brute(a,b,m,1,1),"dlpR",a,b,m,1);}
    // large m known answers
    ll p=1000000000039LL; // check consistency: x found satisfies and is <= brute-free check
    for(int it=0;it<20;it++){ ll a=rng()%p, x=rng()%1000000, b=1; ll bb=a; for(ll e=x;e;e>>=1,bb=(__int128)bb*bb%p) if(e&1) b=(__int128)b*bb%p;
        ll got=discrete_log(a,b,999999999989LL==0?p:p); ll v=1; bb=a; for(ll e=got;e>0;e>>=1,bb=(__int128)bb*bb%p) if(e&1) v=(__int128)v*bb%p; cases++; if(got<0||got>x||v!=b){fails++; printf("big fail\n");} }
    ll huge=(ll)1e18; chk(discrete_log(huge, md(huge,7)*md(huge,7)%7, 7), brute(huge, md(huge,7)*md(huge,7)%7,7,1,0),"huge",huge,0,7,1);
    chk(discrete_log(-huge,3,1000003),brute(-huge,3,1000003,1,0),"neghuge",-huge,3,1000003,1);
    printf("DL cases=%lld fails=%lld\n",cases,fails); }
