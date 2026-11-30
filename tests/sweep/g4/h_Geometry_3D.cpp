#include "pre.h"
#include "09_Geometry/Geometry_3D.cpp"
mt19937_64 rng(22);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
P3 rp(int C=5){return P3(R(-C,C),R(-C,C),R(-C,C));}
#define CHK(c,msg) do{ if(!(c)){printf("FAIL %s it=%lld\n",msg,it);return 1;} }while(0)
// integer 2D-on-plane polygon area: project points on plane with normal n, area of convex hull = |cross sum| / (2|n|) ... use 3D cross sums
double polyArea3(vector<P3> pts, P3 n){ // exact: project to the axis plane of the largest normal component
    int ax = fabs(n.x)>=fabs(n.y)&&fabs(n.x)>=fabs(n.z)?0: fabs(n.y)>=fabs(n.z)?1:2;
    vector<pair<ll,ll>> q; for(auto&p:pts){ ll X=llround(p.x),Y=llround(p.y),Z=llround(p.z); if(ax==0)q.push_back({Y,Z}); else if(ax==1)q.push_back({X,Z}); else q.push_back({X,Y}); }
    sort(q.begin(),q.end()); q.erase(unique(q.begin(),q.end()),q.end()); if(q.size()<3) return 0;
    auto cr=[](pair<ll,ll> o,pair<ll,ll> a,pair<ll,ll> b){return (a.first-o.first)*(b.second-o.second)-(a.second-o.second)*(b.first-o.first);};
    vector<pair<ll,ll>> h(2*q.size()); ll k=0;
    for(size_t i=0;i<q.size();i++){ while(k>=2&&cr(h[k-2],h[k-1],q[i])<=0)k--; h[k++]=q[i]; }
    for(ll i=(ll)q.size()-2,t=k+1;i>=0;i--){ while(k>=t&&cr(h[k-2],h[k-1],q[i])<=0)k--; h[k++]=q[i]; } k--;
    ll s2=0; for(ll i=0;i<k;i++) s2+=h[i].first*h[(i+1)%k].second-h[i].second*h[(i+1)%k].first;
    double comp = ax==0?n.x: ax==1?n.y:n.z; return fabs((double)s2)/2*norm(n)/fabs(comp);
}
signed main(){
    int cases=0;
    for(int it=0;it<3000;it++){
        int n=R(1,9); vector<P3> p(n); int mode=R(0,4); for(auto&x:p){ x=rp(it%2?2:5); if(mode==1) x.z=1; if(mode==2){ x.y=x.x; } }
        if(mode==3 && n>2){ p[1]=p[0]; }
        Hull_3D H(p);
        // brute facets: planes through triples with all points on one side
        vector<pair<P3,double>> planes; // unit normal outward, d
        for(int i=0;i<n;i++)for(int j=0;j<n;j++)for(int k=0;k<n;k++){ P3 nn=cross(p[j]-p[i],p[k]-p[i]); if(norm(nn)<1e-9) continue;
            bool ok=true,anyNeg=false; for(auto&q:p){ double s=dot(nn,q-p[i]); if(s>1e-9) ok=false; if(s<-1e-9) anyNeg=true;} if(!ok||!anyNeg) continue;
            P3 u=unit(nn); double d=dot(u,p[i]); bool dup=false; for(auto&[m,dd]:planes) if(norm(m-u)<1e-9&&fabs(dd-d)<1e-9) dup=true; if(!dup) planes.push_back({u,d}); }
        double V=0,A=0; P3 cen; for(auto&q:p)cen=cen+q; cen=cen/n;
        for(auto&[u,d]:planes){ vector<P3> on; for(auto&q:p) if(fabs(dot(u,q)-d)<1e-9) on.push_back(q); double ar=polyArea3(on,u); A+=ar; V+=ar*(d-dot(u,cen))/3; }
        if(fabs(H.volume()-V)>=1e-6){printf("vol got %f exp %f mode %lld n %lld faces %lld planes %lld\n",H.volume(),V,mode,n,(ll)H.faces.size(),(ll)planes.size()); for(auto&x:p)printf("(%g,%g,%g) ",x.x,x.y,x.z); puts("");}
        CHK(fabs(H.volume()-V)<1e-6,"volume"); CHK(fabs(H.area()-A)<1e-6,"area");
        if(planes.empty()) CHK(H.faces.empty(),"degenerate faces");
        for(auto&f:H.faces) for(auto&q:p) CHK(orient(p[f.a],p[f.b],p[f.c],q)<=1e-9,"face orientation");
        for(int t=0;t<5;t++){ P3 q=rp(6); if(R(0,1)&&n) q=p[R(0,n-1)]; bool e=!planes.empty(); for(auto&[u,d]:planes) if(dot(u,q)-d>1e-9) e=false; CHK(H.contains(q)==e,"contains"); }
        // primitives
        P3 a=rp(),b=rp(),c=rp(),q=rp();
        if(norm(cross(b-a,c-a))>1e-9){ Plane pl(a,b,c); P3 pr=pl.proj(q); CHK(fabs(pl.side(pr))<1e-9,"proj on plane"); CHK(fabs(dist(pr,q)-pl.dist(q))<1e-9,"plane dist");
            P3 rf=pl.refl(q); CHK(fabs(pl.side(rf)+pl.side(q))<1e-9 && norm((rf+q)/2-pr)<1e-9,"refl");
            CHK((pl.side(q)>1e-9)==(orient(a,b,c,q)>1e-9),"side sign");
            if(norm(q-a)>0){ Line3 l(a,q); P3 x; bool ok=line_plane(l,Plane(cross(b-c,c-q+P3(1,0,0)),b),x); (void)ok; }
            P3 d1=rp(),d2=rp(); if(norm(d1-d2)>0){ Line3 l(d1,d2); P3 x; bool ok=line_plane(l,pl,x); double den=dot(l.d,pl.n); CHK(ok==(fabs(den)>=1e-9),"lp ok"); if(ok){ CHK(fabs(pl.side(x))<1e-7 && l.dist(x)<1e-7,"lp point"); } } }
        if(norm(b-a)>0){ Line3 l(a,b); P3 pr=l.proj(q); CHK(fabs(dot(pr-q,l.d))<1e-9 && l.dist(pr)<1e-9 && fabs(dist(pr,q)-l.dist(q))<1e-9,"line proj");
            // seg_point_dist brute
            double bs=1e18; for(int s=0;s<=100000;s++){ double t=s/100000.0; bs=min(bs,dist(a+(b-a)*t,q)); } CHK(fabs(bs-seg_point_dist(a,b,q))<1e-4,"seg dist");
            P3 e1=rp(),e2=rp(); if(norm(e2-e1)>0){ Line3 m(e1,e2); double ll_=line_line_dist(l,m);
                // brute: minimize over s via closed form for each s with proj
                double best=1e18; for(int s=-2000;s<=2000;s++){ P3 x=l.o+l.d*(s/100.0); best=min(best,m.dist(x)); }
                CHK(ll_<=best+1e-9 && best-ll_<1e-1,"line_line_dist");
                if(norm(cross(l.d,m.d))>1e-9){ P3 x=closest_on_first(l,m); CHK(l.dist(x)<1e-7 && fabs(m.dist(x)-ll_)<1e-7,"closest_on_first"); } } }
        else CHK(fabs(seg_point_dist(a,b,q)-dist(a,q))<1e-12,"seg degenerate");
        cases++;
    }
    printf("Geometry_3D OK %lld cases\n",cases);
}
