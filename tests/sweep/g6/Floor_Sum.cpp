#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Floor_Sum.cpp"
mt19937_64 rng(12);
__int128 fl(__int128 a,__int128 b){ __int128 q=a/b; if((a%b!=0)&&((a<0)!=(b<0))) q--; return q; }
signed main(){ long long cases=0,fails=0;
    for(int it=0;it<200000;it++){ ll n=rng()%10, m=rng()%10+1, a=(ll)(rng()%41)-20, b=(ll)(rng()%41)-20;
        int mode=it%5; if(mode==1){ m=rng()%4294967295ULL+1; a=(ll)(rng()%4000000001ULL)-2000000000; b=(ll)(rng()%4000000001ULL)-2000000000; n=rng()%2000; }
        if(mode==2){ m=1; } if(mode==3){ a=(ll)(rng()%(1ULL<<40))-(1LL<<39); b=(ll)(rng()%(1ULL<<40))-(1LL<<39); m=rng()%1000+1; n=rng()%300; }
        __int128 w=0; for(ll i=0;i<n;i++) w+=fl((__int128)a*i+b,m); cases++;
        ll g=floor_sum(n,m,a,b); if((__int128)g!=w){ fails++; if(fails<10) printf("n=%lld m=%lld a=%lld b=%lld got %lld want %lld\n",n,m,a,b,g,(ll)w);} }
    // large n: compare with independent loop chunked? use n = 2^32-1, a=1,b=0,m=1 -> n(n-1)/2
    ll n=4294967295LL; ll g=floor_sum(n,1,1,0); cases++; if((__int128)g!=(__int128)n*(n-1)/2) fails++;
    g=floor_sum(n,4294967295LL,4294967294LL,4294967294LL); __int128 w=0; // closed form check via symmetry: floor((a i + b)/m), a=b=m-1: = floor((m-1)(i+1)/m) = i+1 - ceil((i+1)/m) = i for i+1<=m
    for(ll i=0;i<n;i++) w+=i; cases++; if((__int128)g!=w){ fails++; printf("big2 %lld\n",g);} 
    printf("FS cases=%lld fails=%lld\n",cases,fails); }
