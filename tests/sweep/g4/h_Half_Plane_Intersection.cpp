#include "pre.h"
#include "09_Geometry/Half_Plane_Intersection.cpp"
using ll=long long;
mt19937_64 rng(23);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
using HPI=Half_Plane_Intersection; using P=HPI::P; using T=long double;
vector<P> clip(vector<P> poly, P a, P b){ vector<P> r; int n=poly.size(); for(int i=0;i<n;i++){ P u=poly[i],v=poly[(i+1)%n]; T cu=HPI::cross(b-a,u-a), cv=HPI::cross(b-a,v-a);
    if(cu>=0) r.push_back(u); if((cu>0&&cv<0)||(cu<0&&cv>0)){ T t=cu/(cu-cv); r.push_back(u+(v-u)*t);} } return r; }
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        HPI H; int n=R(0,7); vector<pair<P,P>> L;
        for(int i=0;i<n;i++){ P a(R(-5,5),R(-5,5)),b(R(-5,5),R(-5,5)); if(a.x==b.x&&a.y==b.y) b.x+=1;
            if(i>0&&R(0,3)==0){ a=L[R(0,i-1)].first; b=L.back().second; if(a.x==b.x&&a.y==b.y) b.y+=1; }
            if(i>0&&R(0,4)==0){ auto pr=L[R(0,i-1)]; if(R(0,1)) swap(pr.first,pr.second); P sh(R(-2,2),R(-2,2)); a=pr.first+sh; b=pr.second+sh; } // parallel / antiparallel
            L.push_back({a,b}); }
        bool abc=R(0,4)==0;
        vector<P> poly={P(1e9,1e9),P(-1e9,1e9),P(-1e9,-1e9),P(1e9,-1e9)};
        for(auto&[a,b]:L){ if(abc){ T A=-(b.y-a.y), B=(b.x-a.x), C=A*a.x+B*a.y; // left of a->b: cross(b-a, p-a)>=0 <=> -(dy)x+dx y >= -(dy)ax+dx ay  => A' = dy, B'=-dx  ... use <=:
                H.add_abc(-A,-B,-C);} else H.add(a,b); poly=clip(poly,a,b); }
        auto sol=H.solve(); T ea=HPI::area(poly), ga=HPI::area(sol); T mc=1; for(auto&q:poly)mc=max({mc,fabsl(q.x),fabsl(q.y)}); for(auto&q:sol)mc=max({mc,fabsl(q.x),fabsl(q.y)});
        if(fabsl(ea-ga)>1e-6L*max((T)1,ea)+1e-16L*mc*mc){printf("FAIL it=%lld n=%lld abc=%lld got %.6Lf exp %.6Lf\n",it,n,abc,ga,ea); for(auto&[a,b]:L)printf("(%Lg,%Lg)->(%Lg,%Lg) ",a.x,a.y,b.x,b.y); puts(""); return 1;}
        cases++;
    }
    printf("Half_Plane_Intersection OK %lld cases\n",cases);
}
