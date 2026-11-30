#include "pre.h"
#include "09_Geometry/Segment_Intersections.cpp"
mt19937_64 rng(28);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
bool onSeg(PT a,PT b,PT p){ return cross(a,b,p)==0 && min(a.x,b.x)<=p.x&&p.x<=max(a.x,b.x)&&min(a.y,b.y)<=p.y&&p.y<=max(a.y,b.y); }
bool brute(PT a,PT b,PT c,PT d){ auto s=[](ll v){return (v>0)-(v<0);};
    if(onSeg(a,b,c)||onSeg(a,b,d)||onSeg(c,d,a)||onSeg(c,d,b)) return true;
    return s(cross(a,b,c))*s(cross(a,b,d))<0 && s(cross(c,d,a))*s(cross(c,d,b))<0; }
signed main(){
    int cases=0;
    for(int it=0;it<40000;it++){
        bool big=it%4==0; ll C=big?1000000000LL:4; int n=R(1,7);
        vector<pair<PT,PT>> s(n); for(auto&[a,b]:s){ a=PT(R(-C,C),R(-C,C)); b= R(0,6)==0? a : PT(R(-C,C),R(-C,C)); if(big&&R(0,1)){ a.x=R(0,1)?C:-C; } if(R(0,4)==0) b.x=a.x; }
        if(n>1&&R(0,5)==0) s[1]=s[0];
        bool any=false; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){ bool e=brute(s[i].first,s[i].second,s[j].first,s[j].second); if(segments_intersect(s[i].first,s[i].second,s[j].first,s[j].second)!=e){puts("FAIL single");return 1;} any|=e; }
        auto [i,j]=any_intersection(s);
        if(!any){ if(i!=-1||j!=-1){puts("FAIL false positive");return 1;} }
        else { if(i<0||j<0||i==j||!brute(s[i].first,s[i].second,s[j].first,s[j].second)){printf("FAIL it=%lld n=%lld got (%lld,%lld)\n",it,n,i,j); for(auto&[a,b]:s)printf("(%lld,%lld)-(%lld,%lld) ",a.x,a.y,b.x,b.y); puts(""); return 1;} }
        cases++;
    }
    int none=0;
    for(int it=0;it<20000;it++){ int n=R(2,25); ll C=30; vector<pair<PT,PT>> s(n); for(auto&[a,b]:s){ a=PT(R(-C,C),R(-C,C)); b=PT(a.x+R(-3,3),a.y+R(-3,3)); }
        bool any=false; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) any|=brute(s[i].first,s[i].second,s[j].first,s[j].second);
        auto [i,j]=any_intersection(s); if(!any){none++; if(i!=-1){puts("FAIL2 fp");return 1;}} else if(i<0||i==j||!brute(s[i].first,s[i].second,s[j].first,s[j].second)){puts("FAIL2 miss");return 1;} cases++; }
    printf("(no-intersection cases: %lld)\n",none);
    printf("Segment_Intersections OK %lld cases\n",cases);
}
