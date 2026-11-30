#include "pre.h"
#include "09_Geometry/Closest_Pair.cpp"
mt19937_64 rng(19);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        int n=R(1,9); ll C= it%3==0 ? 1000000000LL : 5; vector<PT> p(n);
        for(auto&q:p){ q=PT(R(-C,C),R(-C,C)); if(it%3==0&&R(0,1)) q=PT(R(0,1)?C:-C,R(0,1)?C:-C); }
        if(it%7==0) for(auto&q:p) q.y=p[0].y; // collinear horizontal
        if(it%11==0) for(auto&q:p) q.x=p[0].x;
        auto r=closest_pair(p);
        if(n<2){ if(r.i!=-1||r.j!=-1){puts("FAIL n<2");return 1;} cases++; continue; }
        ll best=LLONG_MAX; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) best=min(best,norm2(p[i]-p[j]));
        if(r.d2!=best||!(r.i<r.j)||r.j>=n||r.i<0||norm2(p[r.i]-p[r.j])!=best){printf("FAIL n=%lld got %lld exp %lld\n",n,r.d2,best);return 1;}
        cases++;
    }
    // larger random vs brute
    for(int it=0;it<300;it++){ int n=R(2,300); vector<PT> p(n); ll C= it%2?1000000000LL:20; for(auto&q:p) q=PT(R(-C,C),R(-C,C));
        ll best=LLONG_MAX; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) best=min(best,norm2(p[i]-p[j]));
        if(closest_pair(p).d2!=best){puts("FAIL big");return 1;} cases++; }
    printf("Closest_Pair OK %lld cases\n",cases);
}
