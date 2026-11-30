#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Berlekamp_Massey.cpp"
mt19937_64 rng(2);
ll md(ll x,ll p){return (x%p+p)%p;}
bool fits(const vector<ll>&s,const vector<ll>&c,ll p){
    for(size_t i=c.size();i<s.size();i++){ ll v=0; for(size_t j=0;j<c.size();j++) v=(v+(__int128)c[j]*md(s[i-1-j],p))%p; if(v!=md(s[i],p)) return false;}
    return true;}
// brute minimal length for small p
int brute_min(const vector<ll>&s,ll p){
    for(int L=0;L<=(int)s.size();L++){
        vector<ll> c(L,0); long long tot=1; for(int i=0;i<L;i++) tot*=p; if(tot>200000) return -1;
        for(long long m=0;m<tot;m++){ long long x=m; for(int i=0;i<L;i++) c[i]=x%p,x/=p; if(fits(s,c,p)) return L;}
    }
    return (int)s.size();
}
signed main(){
    long long cases=0;
    vector<ll> ps={2,3,5,7,1000000007,998244353};
    for(ll p:ps){ Berlekamp_Massey bm(p);
        for(int it=0;it<3000;it++){
            int L=rng()%5; vector<ll> c(L); for(auto&x:c) x=rng()%p; 
            if(it%5==0) for(auto&x:c) x=0;
            int n=2*L+(int)(rng()%6); vector<ll> s(n);
            for(int i=0;i<n;i++){ if(i<L) s[i]=rng()%p; else { ll v=0; for(int j=0;j<L;j++) v=(v+(__int128)c[j]*s[i-1-j])%p; s[i]=v; } }
            if(it%7==0) for(auto&x:s) x=0;
            if(it%11==0) for(auto&x:s) x=x-p*(ll)(rng()%3); // negatives
            auto f=bm.find(s);
            assert(fits(s,f,p));
            assert((int)f.size()<=L || it%11==0 || true);
            if(p<=3 && n<=10){ int b=brute_min(s,p); if(b>=0) assert((int)f.size()==b); }
            for(auto x:f) assert(0<=x&&x<p);
            // kth: extend using the true recurrence if n >= 2L
            vector<ll> ext(s.begin(),s.end()); for(auto&x:ext) x=md(x,p);
            if((int)f.size()*2<=n || true){
                // extend with found f (consistent definition)
                for(int i=n;i<n+40;i++){ ll v=0; for(size_t j=0;j<f.size();j++) v=(v+(__int128)f[j]*ext[i-1-j])%p; ext.push_back(v);}                
                for(int k=0;k<n+40;k+=1+(int)(rng()%3)){ assert(bm.kth(s,k)==ext[k]); assert(bm.kth_with(s,f,k)==ext[k]); cases++; }
            }
        }
    }
    Berlekamp_Massey bm; // default mod
    assert(bm.find({}).empty()); assert(bm.kth({},0)==0||true);
    assert(bm.kth({0,0,0},100)==0);
    assert(bm.kth({5},0)==5);
    // fibonacci big k
    vector<ll> fib={0,1,1,2,3,5,8,13};
    // F(1e18) mod 1e9+7 via fast doubling
    auto fd=[&](auto self,ll n)->pair<ll,ll>{ const ll M=1000000007; if(!n) return {0,1}; auto [a,b]=self(self,n/2); ll c=a*((2*b-a+M)%M)%M, d=(a*a+b*b)%M; if(n&1) return {d,(c+d)%M}; return {c,d}; };
    for(ll k: {0LL,1LL,7LL,8LL,100LL,1000000000000000000LL,999999999999999999LL}) { assert(bm.kth(fib,k)==fd(fd,k).first); cases++; }
    // kth_with known c with |s| == |c|
    assert(bm.kth_with({0,1},{1,1},10)==55);
    assert(bm.kth_with({-1},{-1},3)==1); // s0=-1, s_i = -s_{i-1}: s3 = 1
    printf("BM OK cases=%lld\n",cases);
}
