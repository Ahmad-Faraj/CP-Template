#include "pre.h"
#include "05_DP/XOR_Equation.cpp"
mt19937_64 rng(17);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        ll a=R(0,31),lo=R(0,40),hi=R(0,40),L=R(0,40),Rr=R(0,40);
        ll e=0; for(ll x=L;x<=Rr;x++){ll y=x^a; if(lo<=y&&y<=hi)e++;}
        if(XOR_Equation::count(L,Rr,a,lo,hi)!=e){printf("FAIL count a=%lld lo=%lld hi=%lld L=%lld R=%lld\n",a,lo,hi,L,Rr);return 1;}
        auto iv=XOR_Equation::ranges(a,lo,hi); set<ll> got; for(auto [s,t]:iv) for(ll x=s;x<=t;x++){ if(got.count(x)){puts("FAIL overlap");return 1;} got.insert(x);} 
        set<ll> ex; for(ll y=lo;y<=hi;y++) ex.insert(y^a); if(got!=ex){puts("FAIL ranges");return 1;}
        cases++;
    }
    for(int it=0;it<5000;it++){
        int n=R(1,4); vector<ll>A(n); for(auto&x:A)x=R(0,9); ll X=R(0,15);
        ll e=0; vector<ll> x(n,0);
        function<void(int,ll)> rec=[&](int i,ll acc){ if(i==n){e+=acc==X;return;} for(ll v=0;v<=A[i];v++)rec(i+1,acc^v);} ; rec(0,0);
        ll got=XOR_Equation::count_tuples(A,X,1000000007);
        if(got!=e){printf("FAIL tuples X=%lld got %lld exp %lld:",X,got,e);for(ll v:A)printf(" %lld",v);puts("");return 1;}
        cases++;
    }
    // big values: count_tuples with n=1 -> [X<=A]
    ll A1=(1LL<<61)+12345; if(XOR_Equation::count_tuples({A1},A1-1,1000000007)!=1||XOR_Equation::count_tuples({A1},A1+1,1000000007)!=0){puts("FAIL big");return 1;}
    // n=2, A=(B,B): count = B+1 for X=0
    ll B=1000000000000LL; if(XOR_Equation::count_tuples({B,B},0,1000000007)!=(B+1)%1000000007){puts("FAIL big2");return 1;}
    if(XOR_Equation::count(0,(1LL<<61),5,0,(1LL<<61)-1)!=(1LL<<61)){puts("FAIL bigcount");return 1;}
    printf("XOR_Equation OK %lld cases\n",cases);
}
