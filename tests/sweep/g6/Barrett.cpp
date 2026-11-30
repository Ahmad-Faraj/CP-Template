#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Barrett.cpp"
typedef unsigned long long U; typedef unsigned __int128 L;
mt19937_64 rng(1);
signed main(){
    long long cases=0;
    vector<U> ms={1,2,3,4,5,7,1000000007,998244353,4294967295ULL,4294967291ULL,2147483648ULL,65536,4294967294ULL};
    for(int it=0;it<3000;it++) ms.push_back(rng()%20+1), ms.push_back((rng()>>32)|1);
    for(U m:ms){ if(m==0) continue;
        Barrett br((unsigned)m);
        assert(br.umod()==(unsigned)m);
        for(int t=0;t<50;t++){
            U a=rng()%m,b=rng()%m; vector<U> as={a,0,m-1}, bs={b,0,m-1};
            for(U x:as)for(U y:bs){ assert(br.mul(x,y)==(x*y)%m); cases++; }
            U z=(U)(((L)(m)*m-1)%((L)1<<64)); if((L)m*m>((L)1<<64)) z=rng(); else z = (L)m*m==0?0:rng()%((U)((L)m*m));
            assert(br.reduce(z)==z%m); assert(br.reduce(0)==0);
        }
    }
    vector<U> fs={1,2,3,(U)-1,(U)-2,(1ULL<<63),(1ULL<<63)+1,1000000007,(1ULL<<32)};
    for(int it=0;it<3000;it++) fs.push_back(rng()%30+1), fs.push_back(rng()), fs.push_back(rng()>>(rng()%63));
    for(U b:fs){ if(!b) continue; Fast_Mod fm(b);
        vector<U> xs={0,1,(U)-1,(U)-2,b,b-1,b+1,2*b,(U)-1-b};
        for(int t=0;t<30;t++) xs.push_back(rng());
        for(U x:xs){ assert(fm.reduce(x)==x%b); cases++; } }
    vector<U> mm={1,3,5,7,1000000007,998244353,(1ULL<<62)-1,(1ULL<<62)-57,(1ULL<<61)-1,4611686018427387847ULL};
    for(int it=0;it<3000;it++) mm.push_back((rng()%(1ULL<<62))|1), mm.push_back((rng()%40)|1);
    for(U m:mm){ if(m>=(1ULL<<62)) continue; Montgomery mg(m);
        for(int t=0;t<30;t++){ U a=rng()%m,b=rng()%m; vector<U> as={a,0,m-1,1};
            for(U x:as){ U A=mg.to(x),B=mg.to(b); assert(mg.from(mg.mul(A,B))==(U)((L)x*b%m));
                assert(mg.from(A)==x%m);
                U e=rng()%1000; if(t%3==0) e=rng(); if(t%7==0) e=0;
                U r=1%m, bb=x%m; for(U ee=e;ee;ee>>=1,bb=(U)((L)bb*bb%m)) if(ee&1) r=(U)((L)r*bb%m);
                assert(mg.pow(x,e)==r); cases++; }
            U big=rng(); assert(mg.from(mg.to(big))==big%m);
        } }
    printf("Barrett OK cases=%lld\n",cases);
}
