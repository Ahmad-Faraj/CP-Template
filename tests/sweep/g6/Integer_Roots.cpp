#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Integer_Roots.cpp"
mt19937_64 rng(17);
typedef unsigned long long U; typedef unsigned __int128 L;
L pw(L r,int k){ L x=1; for(int i=0;i<k;i++){ x*=r; if(x>((L)1<<70)) return (L)1<<70; } return x; }
U bf(U n,int k){ if(k==1) return n; // binary search exact
    U lo=0,hi= k==1? n : (k==2? (1ULL<<32) : k==3? (1ULL<<22) : k<=6? (1ULL<<16) : k<=13? (1ULL<<10) : 64); if(hi>n) hi=max<U>(n,1); while(lo<hi){ U mid=lo+(hi-lo+1)/2; if(pw(mid,k)<=n) lo=mid; else hi=mid-1;} return lo; }
signed main(){ long long cases=0,fails=0; using IR=Integer_Roots;
    vector<U> ns; for(U i=0;i<3000;i++) ns.push_back(i); ns.push_back(~0ULL); ns.push_back(~0ULL-1);
    for(U r=2;r<=100000;r+= (r<1000?1:997)) for(int k=2;k<=6;k++){ L v=pw(r,k); if(v<=(L)~0ULL){ ns.push_back((U)v); ns.push_back((U)v-1); ns.push_back((U)v+1);} }
    for(U r: {4294967295ULL,4294967296ULL,3037000499ULL,3037000500ULL,2642245ULL,2642246ULL,1000000ULL,1000000000ULL}) for(int k=2;k<=3;k++){ L v=pw(r,k); if(v<=(L)~0ULL){ ns.push_back((U)v); ns.push_back((U)v-1); if((U)v+1) ns.push_back((U)v+1);} }
    for(int k=2;k<64;k++){ L v=pw(2,k); if(v<=(L)~0ULL){ ns.push_back((U)v); ns.push_back((U)v-1);} }
    for(int i=0;i<20000;i++) ns.push_back(rng()>>(rng()%64)), ns.push_back((U)1e18+rng()%1000);
    for(U n:ns){
        U s=bf(n,2); cases++; if(IR::sqrt_floor(n)!=s){fails++; if(fails<10) printf("sqrt %llu\n",n);} if(IR::is_square(n)!=( (L)s*s==n)) fails++;
        U c=bf(n,3); if(IR::cbrt_floor(n)!=c){fails++; if(fails<10) printf("cbrt %llu\n",n);} if(IR::is_cube(n)!=((L)c*c*c==n)) fails++;
        for(int k: {1,2,3,4,5,7,13,40,63,64,70}){ U r = k>=64? (n>=1?1:0) : bf(n,k); cases++; if(IR::root_floor(n,k)!=r){fails++; if(fails<20) printf("root n=%llu k=%d got %llu want %llu\n",n,k,IR::root_floor(n,k),r);} 
            U rc = pw(r,k)==n? r : r+1; if(k>=64 && n>=2) rc=2; if(n==0) rc=0; if(n==1) rc=1;
            if(k<64||n<=1) { if(IR::root_ceil(n,k)!=rc){fails++; if(fails<20) printf("ceil n=%llu k=%d got %llu want %llu\n",n,k,IR::root_ceil(n,k),rc);} }
            if(IR::is_kth_power(n,k)!=(pw(r,k)==n && k<64 ? true : (k>=64 ? n<=1 : false))) {fails++; if(fails<20) printf("iskth n=%llu k=%d\n",n,k);} }
        // perfect power
        auto [a,b]=IR::perfect_power(n); cases++; if(n>=2){ if(pw(a,b)!=n) fails++; for(int bb=b+1;bb<64;bb++){ U r=bf(n,bb); if(r>=2 && pw(r,bb)==n){ fails++; if(fails<20) printf("pp n=%llu\n",n); break; } } }
    }
    printf("IR cases=%lld fails=%lld\n",cases,fails); }
