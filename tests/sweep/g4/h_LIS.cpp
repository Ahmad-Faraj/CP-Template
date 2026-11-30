#include "pre.h"
#include "05_DP/LIS.cpp"
mt19937_64 rng(10);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<6000;it++){
        int n=R(0,9); vector<long long>a(n); ll V=R(1,4); for(auto&x:a)x=R(-V,V);
        if(it%10==0) sort(a.begin(),a.end()); if(it%10==1) sort(a.rbegin(),a.rend());
        for(int st=0;st<2;st++){
            auto ok=[&](ll x,ll y){return st? x<y : x<=y;};
            vector<ll>e(n); for(int i=0;i<n;i++){e[i]=1;for(int j=0;j<i;j++)if(ok(a[j],a[i]))e[i]=max(e[i],e[j]+1);}
            ll len=0; for(ll x:e)len=max(len,x);
            // count by mask
            ll cnt=0,best=0; for(int m=0;m<(1<<n);m++){ll last=LLONG_MIN;bool g=true;int c=0;bool first=true; for(int i=0;i<n;i++)if(m>>i&1){if(!first&&!ok(last,a[i]))g=false;last=a[i];first=false;c++;} if(!g)continue; if(c>best)best=c,cnt=0; if(c==best)cnt++;}
            if(lis_length(a,st)!=len){puts("FAIL len");return 1;}
            auto E=lis_ending_at(a,st); for(int i=0;i<n;i++) if(E[i]!=e[i]){puts("FAIL ending");return 1;}
            auto idx=lis(a,st); if((ll)idx.size()!=len){puts("FAIL lis size");return 1;}
            for(size_t k=1;k<idx.size();k++) if(idx[k]<=idx[k-1]||!ok(a[idx[k-1]],a[idx[k]])){puts("FAIL lis");return 1;}
            for(ll mod:{1000000007LL,3LL,1LL}){ ll got=count_lis(a,mod,st); if(got!=cnt%mod){printf("FAIL count st=%lld n=%lld got %lld exp %lld\n",st,n,got,cnt);return 1;} }
            cases++;
        }
    }
    printf("LIS OK %lld cases\n",cases);
}
