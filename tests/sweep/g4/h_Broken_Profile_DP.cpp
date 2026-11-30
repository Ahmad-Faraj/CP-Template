#include "pre.h"
#include "05_DP/Broken_Profile_DP.cpp"
mt19937_64 rng(3);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
vector<string> g; int N,M;
ll bt(int pos){
    while(pos<N*M && g[pos/M][pos%M]!='.')pos++;
    if(pos==N*M)return 1;
    int i=pos/M,j=pos%M; ll r=0;
    g[i][j]='x';
    if(j+1<M&&g[i][j+1]=='.'){g[i][j+1]='x';r+=bt(pos+1);g[i][j+1]='.';}
    if(i+1<N&&g[i+1][j]=='.'){g[i+1][j]='x';r+=bt(pos+1);g[i+1][j]='.';}
    g[i][j]='.';return r;
}
signed main(){
    int cases=0;
    for(int it=0;it<3000;it++){
        N=R(0,5);M=R(0,6); if(N*M>24)M=24/max(N,1LL);
        g.assign(N,string(M,'.'));
        int mode=R(0,2);
        for(auto&s:g)for(auto&ch:s) if(mode && R(0,3)==0) ch='#';
        ll exp=bt(0);
        vector<string> gg=g;
        ll mod=R(0,3)==0?R(1,5):1000000007;
        ll got=count_domino_tilings(gg,mod);
        if(got!=exp%mod){printf("FAIL N=%lld M=%lld got %lld exp %lld mod %lld\n",N,M,got,exp,mod);for(auto&s:g)puts(s.c_str());return 1;}
        if(!mode){ll g2=count_domino_tilings(N,M,mod); if(g2!=exp%mod){puts("FAIL nm");return 1;}}
        cases++;
    }
    // known: 8x8 = 12988816
    printf("8x8=%lld (12988816)\n",count_domino_tilings(8,8));
    printf("Broken_Profile_DP OK %lld cases\n",cases);
}
