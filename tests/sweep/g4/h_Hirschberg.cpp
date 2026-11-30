#include "pre.h"
#include "05_DP/Hirschberg.cpp"
mt19937_64 rng(8);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
template<class S,class F> ll bal(const S&a,const S&b,ll ins,ll del,F sub){int n=a.size(),m=b.size();vector<vector<ll>>d(n+1,vector<ll>(m+1));
 for(int i=0;i<=n;i++)for(int j=0;j<=m;j++){if(!i&&!j)d[i][j]=0;else{ll v=LLONG_MAX; if(i)v=min(v,d[i-1][j]+del); if(j)v=min(v,d[i][j-1]+ins); if(i&&j)v=min(v,d[i-1][j-1]+sub(a[i-1],b[j-1])); d[i][j]=v;}}return d[n][m];}
template<class S,class F> bool chk(const S&a,const S&b,ll ins,ll del,F sub){
    ll e=bal(a,b,ins,del,sub);
    auto [c,ops]=Hirschberg::align(a,b,ins,del,sub);
    if(c!=e)return false;
    // ops valid: in order, every i once, every j once, monotone
    ll ci=0,cj=0,cost=0;
    for(auto [i,j]:ops){
        if(i>=0){if(i!=ci)return false;ci++;}
        if(j>=0){if(j!=cj)return false;cj++;}
        if(i<0&&j<0)return false;
        cost+= i<0?ins: j<0?del: sub(a[i],b[j]);
    }
    if(ci!=(ll)a.size()||cj!=(ll)b.size()||cost!=e)return false;
    // lcs
    int n=a.size(),m=b.size(); vector<vector<int>>d(n+1,vector<int>(m+1,0));
    for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)d[i][j]=a[i-1]==b[j-1]?d[i-1][j-1]+1:max(d[i-1][j],d[i][j-1]);
    auto [len,pr]=Hirschberg::lcs(a,b);
    if(len!=d[n][m]||(int)pr.size()!=len)return false;
    for(size_t k=0;k<pr.size();k++){ if(a[pr[k].first]!=b[pr[k].second])return false; if(k&&(pr[k].first<=pr[k-1].first||pr[k].second<=pr[k-1].second))return false;}
    return true;
}
signed main(){
    int cases=0;
    for(int it=0;it<6000;it++){
        int n=R(0,9),m=R(0,9),al=R(1,3);
        string a,b; for(int i=0;i<n;i++)a+='a'+R(0,al-1); for(int i=0;i<m;i++)b+='a'+R(0,al-1);
        ll ins=R(0,4),del=R(0,4); ll sm=R(0,5),mm=R(0,3);
        auto sub=[&](char x,char y)->ll{return x==y?mm*0+ (R(0,0)) : sm;};
        auto sub2=[&](char x,char y)->ll{return x==y?0:sm;};
        if(!chk(a,b,1,1,[](auto x,auto y)->ll{return x!=y;})){printf("FAIL ed '%s' '%s'\n",a.c_str(),b.c_str());return 1;}
        if(!chk(a,b,ins,del,sub2)){printf("FAIL w '%s' '%s' %lld %lld %lld\n",a.c_str(),b.c_str(),ins,del,sm);return 1;}
        // asymmetric sub matrix
        ll W[3][3]; for(auto&r:W)for(auto&x:r)x=R(0,6);
        auto sub3=[&](char x,char y)->ll{return W[x-'a'][y-'a'];};
        if(!chk(a,b,ins,del,sub3)){printf("FAIL m '%s' '%s'\n",a.c_str(),b.c_str());return 1;}
        vector<long long> va(n),vb(m); for(auto&x:va)x=R(-1,1); for(auto&x:vb)x=R(-1,1);
        if(!chk(va,vb,1,1,[](auto x,auto y)->ll{return x!=y;})){puts("FAIL vec");return 1;}
        (void)sub; cases+=4;
    }
    printf("Hirschberg OK %lld cases\n",cases);
}
