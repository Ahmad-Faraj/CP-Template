#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Faulhaber.cpp"
mt19937_64 rng(11);
bool isp(ll x){ if(x<2) return 0; for(ll d=2;d*d<=x;d++) if(x%d==0) return 0; return 1; }
ll pw(ll b,ll e,ll p){ ll r=1%p; b%=p; for(;e;e>>=1,b=(__int128)b*b%p) if(e&1) r=(__int128)r*b%p; return r; }
ll direct(ll n,ll k,ll p){ ll s=0; for(ll i=1;i<=n;i++) s=(s+pw(i,k,p))%p; return s; }
signed main(){ long long cases=0,fails=0;
    auto chk=[&](ll g,ll w,const char*s,ll K,ll p,ll n,ll k){ cases++; if(g!=w){fails++; if(fails<15) printf("%s K=%lld p=%lld n=%lld k=%lld got %lld want %lld\n",s,K,p,n,k,g,w);} };
    for(int it=0;it<3000;it++){ int K=rng()%12; vector<ll> cand; ll q=K+3; while(!isp(q)) q++; /* mod = K+2 out of scope */ cand.push_back(q); ll q2=q+1; while(!isp(q2)) q2++; cand.push_back(q2); cand.push_back(1000000007); cand.push_back(998244353);
        ll p=cand[rng()%cand.size()]; Faulhaber fh(K,p);
        ll n=rng()%20; if(it%3==0) n=(ll)(rng()>>2); if(it%7==0) n=0;
        ll nr = p<1000? n%p : n; bool ok = nr<=2000; 
        auto all=fh.all_power_sums(n);
        for(int k=0;k<=K;k++){ if(!ok) break; ll w=direct(nr,k,p); chk(fh.power_sum(n,k),w,"ps",K,p,n,k); chk(all[k],w,"all",K,p,n,k);
            auto c=fh.poly(k); ll v=0,x=n%p; for(int j=k+1;j>=0;j--) v=((__int128)v*x+c[j])%p; chk(v,w,"poly",K,p,n,k); }
        if(ok){ vector<ll> P(rng()%(K+2)); for(auto&x:P) x=(ll)(rng()%21)-10; ll w=0; for(ll i=1;i<=nr;i++){ ll v=0; for(int j=(int)P.size()-1;j>=0;j--) v=(((__int128)v*i+P[j])%p+p)%p; w=(w+v)%p; } chk(fh.poly_sum(P,n),w,"psum",K,p,n,-1); }
        // Bernoulli: known B0..B4 = 1, -1/2, 1/6, 0, -1/30
        if(p>31 && K>=4){ auto inv=[&](ll a){return pw(a,p-2,p);}; chk(fh.B[1],(p-inv(2))%p,"B1",K,p,0,1); chk(fh.B[2],inv(6),"B2",K,p,0,2); chk(fh.B[3],0,"B3",K,p,0,3); chk(fh.B[4],(p-inv(30))%p,"B4",K,p,0,4);} 
    }
    printf("Faulhaber cases=%lld fails=%lld\n",cases,fails); }
