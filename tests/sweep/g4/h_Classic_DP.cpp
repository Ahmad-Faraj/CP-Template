#include "pre.h"
#include "05_DP/Classic_DP.cpp"
mt19937_64 rng(4);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
template<class S> int bed(const S&a,const S&b){int n=a.size(),m=b.size();vector<vector<int>>d(n+1,vector<int>(m+1));
 for(int i=0;i<=n;i++)for(int j=0;j<=m;j++){if(!i)d[i][j]=j;else if(!j)d[i][j]=i;else d[i][j]=min({d[i-1][j]+1,d[i][j-1]+1,d[i-1][j-1]+(a[i-1]!=b[j-1])});}return d[n][m];}
template<class S> int blcs(const S&a,const S&b){int n=a.size(),m=b.size();vector<vector<int>>d(n+1,vector<int>(m+1,0));
 for(int i=1;i<=n;i++)for(int j=1;j<=m;j++)d[i][j]=a[i-1]==b[j-1]?d[i-1][j-1]+1:max(d[i-1][j],d[i][j-1]);return d[n][m];}
template<class S> bool issub(const S&s,const S&a){size_t k=0;for(size_t i=0;i<a.size()&&k<s.size();i++)if(a[i]==s[k])k++;return k==s.size();}
template<class S> bool check(const S&a,const S&b){
    int e=bed(a,b),l=blcs(a,b);
    if(edit_distance(a,b)!=e)return false;
    auto [d,ops]=edit_script(a,b); if(d!=e)return false;
    // apply ops
    S out; int cost=0; size_t ia=0,jb=0;
    for(auto&o:ops){
        if(o.type=='M'){if(o.i!=(int)ia||o.j!=(int)jb||a[ia]!=b[jb])return false;out.push_back(a[ia]);ia++;jb++;}
        else if(o.type=='R'){if(o.i!=(int)ia||o.j!=(int)jb||a[ia]==b[jb])return false;out.push_back(b[jb]);ia++;jb++;cost++;}
        else if(o.type=='D'){if(o.i!=(int)ia)return false;ia++;cost++;}
        else if(o.type=='I'){if(o.j!=(int)jb||o.i!=(int)ia)return false;out.push_back(b[jb]);jb++;cost++;}
        else return false;
    }
    if(ia!=a.size()||jb!=b.size()||out!=b||cost!=e)return false;
    if(lcs_length(a,b)!=l)return false;
    S s=lcs(a,b); if((int)s.size()!=l||!issub(s,a)||!issub(s,b))return false;
    return true;
}
signed main(){
    int cases=0;
    for(int it=0;it<5000;it++){
        int n=R(0,8),m=R(0,8); int al=R(1,3);
        string a,b; for(int i=0;i<n;i++)a+='a'+R(0,al-1); for(int i=0;i<m;i++)b+='a'+R(0,al-1);
        if(!check(a,b)){printf("FAIL '%s' '%s'\n",a.c_str(),b.c_str());return 1;}
        vector<long long>va(n),vb(m); for(auto&x:va)x=R(-2,2); for(auto&x:vb)x=R(-2,2);
        if(!check(va,vb)){puts("FAIL vec");return 1;}
        cases+=2;
    }
    if(!check(string(""),string(""))||!check(string("aaaa"),string("aaaa"))||!check(string("aaaa"),string("")))return 1;
    printf("Classic_DP OK %lld cases\n",cases);
}
