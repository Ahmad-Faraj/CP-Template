#include "pre.h"
#include "05_DP/Connected_Component_DP.cpp"
signed main(){
    int cases=0;
    for(ll mod: {1000000007LL, 7LL, 1LL, 2LL})
    for(int n=1;n<=8;n++){
        // generic: all permutations
        Connected_Component_DP cc(n,1,mod);
        for(int i=1;i<=n;i++) cc.step([&](ll j,ll x,auto go){go(j+1,x,j+1);go(j,x,2*j);go(j-1,x,j-1);});
        ll f=1; for(int i=1;i<=n;i++)f=f*i; 
        if(cc.get(1)!=f%mod){printf("FAIL perm n=%lld got %lld\n",n,cc.get(1));return 1;}
        cases++;
        for(int s=1;s<=n;s++)for(int t=1;t<=n;t++){ if(s==t&&n>1)continue; // CEOI guarantees s != t
            vector<int>p(n);iota(p.begin(),p.end(),1); ll cnt=0;
            do{ if(p[0]!=s||p[n-1]!=t)continue; bool ok=true;
                for(int i=1;i+1<n;i++){bool mx=p[i]>p[i-1]&&p[i]>p[i+1], mn=p[i]<p[i-1]&&p[i]<p[i+1]; if(!mx&&!mn)ok=false;}
                // kangaroo also requires alternation: inner local extreme alone implies alternation
                cnt+=ok;}while(next_permutation(p.begin(),p.end()));
            ll got=Connected_Component_DP::kangaroo(n,s,t,mod);
            if(got!=cnt%mod){printf("FAIL kangaroo n=%lld s=%lld t=%lld got %lld exp %lld mod %lld\n",n,s,t,got,cnt,mod);return 1;}
            cases++;
        }
    }
    // X dimension: count perms by number of descents? use X state = sum |p_i - p_{i+1}| skipping; just check out of range ignored
    Connected_Component_DP cc(3,2);
    cc.step([&](ll j,ll x,auto go){go(j+1,x+5,1);go(-1,x,1);go(j+1,x,-1);});
    printf("neg ways: get(1,0)=%lld (expect 1000000006)\n",cc.get(1,0));
    printf("Connected_Component_DP OK %lld cases\n",cases);
}
