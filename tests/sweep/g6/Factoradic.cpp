#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Factoradic.cpp"
mt19937_64 rng(10);
signed main(){ long long cases=0,fails=0; Factoradic f;
    for(int n=0;n<=7;n++){ vector<vector<int>> all; vector<int> p(n); iota(p.begin(),p.end(),0); do all.push_back(p); while(next_permutation(p.begin(),p.end()));
        ll F=all.size();
        for(ll r=0;r<F;r++){ auto &q=all[r]; auto d=f.perm_to_digits(q); 
            for(int i=0;i<n;i++){ int c=0; for(int j=i+1;j<n;j++) if(q[j]<q[i]) c++; if(d[i]!=c) fails++; }
            if(f.digits_to_perm(d)!=q) fails++; if(f.digits_to_number(d)!=r) fails++; if(f.rank(q)!=r) fails++;
            if(f.number_to_digits(r,n)!=d) fails++; if(f.kth_perm(n,r)!=q) fails++;
            ll k=rng()%(3*F+2); if(f.kth_perm(n,k)!=all[k%F]) fails++; if(f.advance(q,k)!=all[(r+k)%F]) fails++;
            ll r2=rng()%F; if(f.add_digits(d,f.perm_to_digits(all[r2]))!=f.number_to_digits((r+r2)%F,n)) fails++;
            cases+=9; } }
    // large n
    for(int it=0;it<20;it++){ int n=rng()%200000+1; vector<int> p(n); iota(p.begin(),p.end(),0); shuffle(p.begin(),p.end(),rng);
        auto d=f.perm_to_digits(p); if(f.digits_to_perm(d)!=p) fails++; ll k=(ll)(rng()>>1);
        auto q=f.advance(p,k); auto d2=f.perm_to_digits(q); auto dk=f.number_to_digits(k,n); if(f.add_digits(d,dk)!=d2) fails++; cases+=2; }
    // n = 20 rank fits ll
    vector<int> p(20); iota(p.rbegin(),p.rend(),0); ll fact20=2432902008176640000LL; if(f.rank(p)!=fact20-1) fails++; if(f.kth_perm(20,fact20-1)!=p) fails++; if(f.kth_perm(20,fact20)!=f.kth_perm(20,0)) fails++; cases+=3;
    printf("Factoradic cases=%lld fails=%lld\n",cases,fails); }
