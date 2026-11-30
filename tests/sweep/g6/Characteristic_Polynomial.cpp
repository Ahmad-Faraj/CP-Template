#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Characteristic_Polynomial.cpp"
mt19937_64 rng(5);
typedef vector<ll> P;
P pmul(const P&a,const P&b,ll p){ P c(a.size()+b.size()-1,0); for(size_t i=0;i<a.size();i++) for(size_t j=0;j<b.size();j++) c[i+j]=(c[i+j]+a[i]*b[j])%p; return c; }
P brute(vector<vector<ll>> a, ll p){ int n=a.size(); P res(n+1,0); vector<int> perm(n); iota(perm.begin(),perm.end(),0);
    if(n==0) return {1%p};
    do{ int inv=0; for(int i=0;i<n;i++) for(int j=i+1;j<n;j++) if(perm[i]>perm[j]) inv++;
        P cur={1%p}; for(int i=0;i<n;i++){ ll v=((-a[i][perm[i]])%p+p)%p; P e = (perm[i]==i)? P{v,1%p} : P{v}; cur=pmul(cur,e,p);} 
        for(size_t i=0;i<cur.size();i++) res[i]=(res[i]+(inv&1? p-cur[i]:cur[i]))%p; }while(next_permutation(perm.begin(),perm.end()));
    for(auto&x:res) x%=p; return res; }
signed main(){ long long cases=0,fails=0; vector<ll> ps={2,3,5,7,998244353,1000000007,2147483647};
    for(int it=0;it<6000;it++){ ll p=ps[rng()%ps.size()]; int n=rng()%7; int V=rng()%3==0?2:(int)(rng()%5+1);
        vector<vector<ll>> a(n,vector<ll>(n)); int mode=rng()%6;
        for(int i=0;i<n;i++) for(int j=0;j<n;j++){ ll x=(ll)(rng()%(2*V+1))-V; if(mode==0) x=0; if(mode==1) x=(rng()%3==0)? x:0; if(mode==2) x=(ll)(rng()%(2*1000000000ULL))-1000000000; if(mode==3) x= (i>j+1)?x:0; if(mode==4) x=(i==j)?x:0; a[i][j]=x; }
        if(mode==5 && n>1) a[1]=a[0];
        auto got=Characteristic_Polynomial(p).get(a); auto w=brute(a,p); cases++;
        if(got!=w){ fails++; if(fails<5){ printf("FAIL n=%d p=%lld mode=%d\n",n,p,mode);} } }
    printf("CP cases=%lld fails=%lld\n",cases,fails); }
