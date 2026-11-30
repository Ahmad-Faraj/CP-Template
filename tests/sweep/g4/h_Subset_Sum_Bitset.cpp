#include "pre.h"
#include "05_DP/Subset_Sum_Bitset.cpp"
mt19937_64 rng(16);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<300;it++){
        int n=R(0,12); vector<ll>a(n); for(auto&x:a){ int t=R(0,9); x= t==0?0: t==1? R(SS_MAX-3,SS_MAX+3) : t==2? R(400000,600000) : R(1,4);} 
        set<ll> sums; for(int m=0;m<(1<<n);m++){ll s=0;for(int i=0;i<n;i++)if(m>>i&1)s+=a[i]; sums.insert(s);}
        auto b1=subset_sums(a), b2=subset_sums_sqrt(a);
        // check: b1 has exactly sums < SS_MAX reachable using only values < SS_MAX
        set<ll> e; for(int m=0;m<(1<<n);m++){ll s=0;bool ok=true;for(int i=0;i<n;i++)if(m>>i&1){if(a[i]>=SS_MAX)ok=false;s+=a[i];} if(ok&&s<SS_MAX)e.insert(s);} 
        if((ll)b1.count()!=(ll)e.size()||(ll)b2.count()!=(ll)e.size()){printf("FAIL count %lld %lld %lld\n",(ll)b1.count(),(ll)b2.count(),(ll)e.size());return 1;}
        for(ll s:e) if(!b1[s]||!b2[s]){puts("FAIL bit");return 1;}
        cases++;
    }
    for(int it=0;it<200;it++){ int n=R(0,200); vector<ll>a(n); for(auto&x:a)x= R(0,20)==0? R(0,500000) : R(0,6);
        if(subset_sums(a)!=subset_sums_sqrt(a)){puts("FAIL dup");return 1;} cases++; }
    printf("Subset_Sum_Bitset OK %lld cases\n",cases);
}
