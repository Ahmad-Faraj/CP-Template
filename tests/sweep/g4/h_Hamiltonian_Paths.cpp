#include "pre.h"
#include "05_DP/Hamiltonian_Paths.cpp"
mt19937_64 rng(7);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<3000;it++){
        int n=R(1,6); Hamiltonian_Paths h(n); vector<vector<ll>> M(n,vector<ll>(n,0));
        int m=R(0,n*n*2);
        for(int e=0;e<m;e++){int u=R(0,n-1),v=R(0,n-1);h.add_edge(u,v); if(u!=v)M[u][v]++;}
        ll mod=R(0,3)==0?R(1,5):1000000007;
        for(int s=0;s<n;s++)for(int t=0;t<n;t++){
            vector<int>p(n);iota(p.begin(),p.end(),0); ll cnt=0;
            do{ if(p[0]!=s||p[n-1]!=t)continue; ll w=1; for(int i=0;i+1<n;i++)w*=M[p[i]][p[i+1]]; cnt+=w;}while(next_permutation(p.begin(),p.end()));
            if(s==t && n>1) cnt=0;
            ll got=h.count(s,t,mod);
            if(got!=cnt%mod){printf("FAIL count n=%lld s=%lld t=%lld got %lld exp %lld\n",n,s,t,got,cnt);return 1;}
            auto path=h.find_path(s,t);
            if(cnt==0){ if(!path.empty()){puts("FAIL path nonempty");return 1;} }
            else { if((int)path.size()!=n||path[0]!=s||path[n-1]!=t){puts("FAIL path");return 1;}
                vector<int>q=path; sort(q.begin(),q.end()); for(int i=0;i<n;i++) if(q[i]!=i){puts("FAIL perm");return 1;}
                for(int i=0;i+1<n;i++) if(!M[path[i]][path[i+1]]){puts("FAIL edge");return 1;} }
            cases++;
        }
        if(h.count()!=h.count(0,n-1)){puts("FAIL default");return 1;}
    }
    printf("Hamiltonian_Paths OK %lld cases\n",cases);
}
