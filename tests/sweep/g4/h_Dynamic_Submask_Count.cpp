#include "pre.h"
#include "05_DP/Dynamic_Submask_Count.cpp"
mt19937_64 rng(6);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<2000;it++){
        int B=R(0,7); Dynamic_Submask_Count d(B); map<ll,ll> ms;
        for(int op=0;op<30;op++){
            int t=R(0,4); ll x=R(0,(1LL<<B)-1);
            if(t==0){d.insert(x);ms[x]++;}
            else if(t==1){ if(ms[x]>0){d.erase(x);ms[x]--;} }
            else if(t==2){ll c=R(-2,3); d.insert(x,c); ms[x]+=c;}
            else {
                ll s=0,p=0; for(auto [a,c]:ms){ if((a&x)==a)s+=c; if((a&x)==x)p+=c;}
                if(d.count_sub(x)!=s||d.count_super(x)!=p){printf("FAIL B=%lld q=%lld\n",B,x);return 1;}
                cases++;
            }
        }
    }
    printf("Dynamic_Submask_Count OK %lld queries\n",cases);
}
