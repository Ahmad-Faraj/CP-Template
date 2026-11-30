#include "pre.h"
#include "09_Geometry/Max_Manhattan_Distance.cpp"
mt19937_64 rng(24);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
ll md(const vector<ll>&a,const vector<ll>&b){ll s=0;for(size_t i=0;i<a.size();i++)s+=llabs(a[i]-b[i]);return s;}
signed main(){
    int cases=0;
    for(int it=0;it<4000;it++){
        int k=R(1,5); ll C= it%4==0? 1000000000LL:3; Max_Manhattan_Distance d(k); vector<vector<ll>> S;
        auto rp=[&](){vector<ll>p(k);for(auto&x:p)x=R(-C,C);return p;};
        for(int op=0;op<30;op++){
            int t=R(0,3);
            if(t==0||S.empty()){ auto p= (!S.empty()&&R(0,2)==0)? S[R(0,S.size()-1)] : rp(); d.insert(p); S.push_back(p); }
            else if(t==1){ int i=R(0,S.size()-1); d.erase(S[i]); S.erase(S.begin()+i); }
            ll e=0; for(auto&a:S)for(auto&b:S)e=max(e,md(a,b));
            if(d.max_pair()!=e){puts("FAIL max_pair");return 1;}
            if(Max_Manhattan_Distance::static_max(S)!=e){puts("FAIL static");return 1;}
            auto q=rp(); ll f=-1; for(auto&a:S)f=max(f,md(a,q)); if(d.farthest(q)!=f){puts("FAIL farthest");return 1;}
            cases++;
        }
    }
    printf("Max_Manhattan_Distance OK %lld checks\n",cases);
}
