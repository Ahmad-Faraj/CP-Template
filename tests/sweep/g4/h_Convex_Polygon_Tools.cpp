#include "pre.h"
#include "09_Geometry/Convex_Polygon_Tools.cpp"
mt19937_64 rng(20);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
vector<PT> hull(vector<PT> p){ sort(p.begin(),p.end()); p.erase(unique(p.begin(),p.end()),p.end()); int n=p.size(); if(n<=1) return p;
    vector<PT> h(2*n); int k=0; for(int i=0;i<n;i++){ while(k>=2&&cross(h[k-2],h[k-1],p[i])<=0)k--; h[k++]=p[i];}
    for(int i=n-2,t=k+1;i>=0;i--){ while(k>=t&&cross(h[k-2],h[k-1],p[i])<=0)k--; h[k++]=p[i];} h.resize(k-1); return h; }
int brute_in(const vector<PT>&h, PT q){ int n=h.size(); if(n==1) return h[0]==q; 
    bool border=false; for(int i=0;i<n;i++){ PT a=h[i],b=h[(i+1)%n]; if(on_segment_ll(a,b,q)) border=true; }
    if(border) return 1; if(n==2) return 0; for(int i=0;i<n;i++) if(cross(h[i],h[(i+1)%n],q)<0) return 0; return 2; }
__int128 area2i(const vector<PT>&p){ __int128 s=0; for(size_t i=0;i<p.size();i++) s+=(__int128)p[i].x*p[(i+1)%p.size()].y-(__int128)p[i].y*p[(i+1)%p.size()].x; return s<0?-s:s; }
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        bool big = it%4==0; ll C= big? (it%8==0? 500000000LL:1000000000LL) : 5;
        int n=R(1,9); vector<PT> pts(n); for(auto&q:pts) q=PT(R(-C,C),R(-C,C));
        if(big && R(0,1)) for(auto&q:pts) q=PT(R(0,1)?C:-C, R(-C,C));
        auto h=hull(pts); int m=h.size();
        for(int t=0;t<10;t++){ PT q= big? (R(0,1)? h[R(0,m-1)] : PT(R(-C,C),R(-C,C))) : PT(R(-6,6),R(-6,6));
            if(big&&m>=2&&R(0,2)==0){ PT a=h[0],b=h[1]; q=a; } // vertices
            int e=brute_in(h,q), g=in_convex(h,q); if(e!=g){printf("FAIL in_convex m=%lld got %lld exp %lld\n",m,g,e);return 1;} }
        ll d=0; for(auto&a:h)for(auto&b:h) d=max(d,norm2(a-b)); if(diameter2(h)!=d){printf("FAIL diam m=%lld\n",m);return 1;}
        if(m>=3){ long double w=1e30L; for(int i=0;i<m;i++){ PT a=h[i],b=h[(i+1)%m]; long double mx=0; for(auto&p:h) mx=max(mx,(long double)cross(a,b,p)/sqrtl((long double)norm2(b-a))); w=min(w,mx);} 
            long double g=min_width(h); if(fabsl(g-w)>1e-6L*max((long double)1,w)){printf("FAIL width got %Lf exp %Lf\n",g,w);return 1;} }
        else if(min_width(h)!=0){puts("FAIL width small");return 1;}
        // Minkowski (coords <= 5e8 for big)
        if(!big || it%8==0){
            int n2=R(1,6); vector<PT> p2(n2); for(auto&q:p2) q=PT(R(-C,C),R(-C,C)); auto h2=hull(p2);
            auto ms=minkowski_sum(h,h2); vector<PT> all; for(auto&a:h)for(auto&b:h2) all.push_back(a+b); auto H=hull(all);
            auto hm=hull(ms); if(hm!=H){printf("FAIL minkowski hull m=%lld m2=%lld\n",m,(ll)h2.size());return 1;}
            for(auto&q:ms) if(brute_in(H,q)!=1 && !(H.size()==1&&H[0]==q)){puts("FAIL minkowski pt not on border");return 1;}
            // CCW order: area via ms equals area of H
            if(area2i(ms)!=area2i(H)){puts("FAIL minkowski area");return 1;}
        }
        // cut
        if(m>=3){ PT a(R(-C,C),R(-C,C)),b(R(-C,C),R(-C,C)); if(a==b) b.x++;
            auto c=cut_polygon(h,a,b); long double ga=area(c);
            // independent: integrate? use clip on reversed orientation too, plus complementary check
            auto c2=cut_polygon(h,b,a); long double tot=(long double)area2i(h)/2;
            // brute independent: collect points with cross>=0 + intersections, hull by angle
            vector<pair<long double,long double>> P; for(int i=0;i<m;i++){ PT u=h[i],v=h[(i+1)%m]; __int128 cu=cross(a,b,u),cv=cross(a,b,v); if(cu>=0)P.push_back({(long double)u.x,(long double)u.y}); if((cu>0&&cv<0)||(cu<0&&cv>0)){ long double t=(long double)cu/((long double)cu-(long double)cv); P.push_back({u.x+(v.x-u.x)*t,u.y+(v.y-u.y)*t}); } }
            long double cxm=0,cym=0; for(auto&p:P)cxm+=p.first,cym+=p.second; long double ba=0; if(P.size()>=3){ cxm/=P.size(); cym/=P.size(); sort(P.begin(),P.end(),[&](auto&x,auto&y){return atan2l(x.second-cym,x.first-cxm)<atan2l(y.second-cym,y.first-cxm);}); for(size_t i=0;i<P.size();i++){auto&u=P[i];auto&v=P[(i+1)%P.size()]; ba+=u.first*v.second-u.second*v.first;} ba=fabsl(ba)/2; }
            long double tol=1e-6L*max((long double)1,tot);
            if(fabsl(ga-ba)>tol || fabsl(ga+area(c2)-tot)>tol){printf("FAIL cut got %Lf brute %Lf tot %Lf other %Lf\n",ga,ba,tot,area(c2));return 1;} }
        cases++;
    }
    printf("Convex_Polygon_Tools OK %lld cases\n",cases);
}
