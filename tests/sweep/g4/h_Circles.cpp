#include "pre.h"
#include "09_Geometry/Circles.cpp"
using ll = long long;
mt19937_64 rng(18);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
const double T=1e-6;
double distLine(pt p, pt a, pt b){ return fabs(circles_detail::cross(b-a,p-a))/abs(b-a); }
#define CHK(c,msg) do{ if(!(c)){printf("FAIL %s it=%lld\n",msg,it);return 1;} }while(0)
double overlapLen(double x, Circle o){ double dx=x-o.c.real(); double h=o.r*o.r-dx*dx; if(h<=0) return 0; return 0; }
double numArea(Circle a, Circle b){ // integrate overlap of vertical chords
    double L=max(a.c.real()-a.r,b.c.real()-b.r), Rr=min(a.c.real()+a.r,b.c.real()+b.r); if(L>=Rr) return 0;
    int S=200000; double s=0, h=(Rr-L)/S;
    for(int i=0;i<S;i++){ double x=L+(i+0.5)*h; auto seg=[&](Circle o,double&lo,double&hi){double dx=x-o.c.real(),q=o.r*o.r-dx*dx; if(q<0){lo=1;hi=0;return;} q=sqrt(q); lo=o.c.imag()-q; hi=o.c.imag()+q;};
        double l1,h1,l2,h2; seg(a,l1,h1); seg(b,l2,h2); s+=max(0.0,min(h1,h2)-max(l1,l2))*h; }
    return s;
}
signed main(){
    int cases=0;
    for(int it=0;it<4000;it++){
        ll cx=R(-5,5),cy=R(-5,5),r=R(1,5); Circle o(pt(cx,cy),r);
        ll ax=R(-5,5),ay=R(-5,5),bx=R(-5,5),by=R(-5,5); pt a(ax,ay),b(bx,by);
        if(!(ax==bx&&ay==by)){
            // exact count: distance^2 from center to line vs r^2: cross^2 vs r^2 * |d|^2
            ll cr=(bx-ax)*(cy-ay)-(by-ay)*(cx-ax), d2=(bx-ax)*(bx-ax)+(by-ay)*(by-ay);
            ll lhs=cr*cr, rhs=r*r*d2; int ec= lhs>rhs?0: lhs==rhs?1:2;
            auto v=circle_line(o,a,b); CHK((int)v.size()==ec,"circle_line count");
            for(pt p:v){ CHK(fabs(abs(p-o.c)-r)<T && distLine(p,a,b)<T,"circle_line pt"); }
            auto w=circle_segment(o,a,b); int cnt=0; for(pt p:v){double t=circles_detail::dot(p-a,b-a)/d2; if(t>-T&&t<1+T)cnt++;}
            CHK((int)w.size()==cnt,"circle_segment");
        }
        // point_in_circle
        { ll px=R(-5,5),py=R(-5,5); ll dd=(px-cx)*(px-cx)+(py-cy)*(py-cy); int e= dd==r*r?1: dd<r*r?2:0; CHK(point_in_circle(o,pt(px,py))==e,"pic"); }
        // circle-circle
        ll dx=R(-5,5),dy=R(-5,5),r2=R(1,5); Circle o2(pt(dx,dy),r2);
        ll D=(dx-cx)*(dx-cx)+(dy-cy)*(dy-cy);
        bool same; auto cc=circle_circle(o,o2,same);
        if(D==0&&r==r2){ CHK(same&&cc.empty(),"same"); }
        else { CHK(!same,"same false"); int e; if(D==0) e=0; else if(D>(r+r2)*(r+r2)||D<(r-r2)*(r-r2)) e=0; else if(D==(r+r2)*(r+r2)||D==(r-r2)*(r-r2)) e=1; else e=2;
            CHK((int)cc.size()==e,"cc count"); for(pt p:cc) CHK(fabs(abs(p-o.c)-r)<T&&fabs(abs(p-o2.c)-r2)<T,"cc pt"); }
        if(it%40==0){ double na=numArea(o,o2), ga=circle_circle_area(o,o2); CHK(fabs(na-ga)<1e-3,"area"); }
        // tangents from point
        { ll qx=R(-6,6),qy=R(-6,6); ll dd=(qx-cx)*(qx-cx)+(qy-cy)*(qy-cy); int e= dd<r*r?0: dd==r*r?1:2; auto t=tangents_from_point(o,pt(qx,qy)); CHK((int)t.size()==e,"tfp count");
          for(pt p:t){ CHK(fabs(abs(p-o.c)-r)<T,"tfp on"); CHK(fabs(circles_detail::dot(p-o.c,pt(qx,qy)-p))<T,"tfp perp"); } }
        // common tangents
        for(int inner=0;inner<2;inner++){
            auto tg=tangents(o,o2,inner); int e;
            if(D==0) e=0; // concentric (equal: none per header)
            else if(!inner){ ll dr=(r-r2)*(r-r2); e= D<dr?0: D==dr?1:2; }
            else { ll sr=(r+r2)*(r+r2); e= D<sr?0: D==sr?1:2; }
            if((int)tg.size()!=e){printf("FAIL tangents count inner=%lld got %lld exp %lld c1=(%lld,%lld,%lld) c2=(%lld,%lld,%lld)\n",inner,(ll)tg.size(),e,cx,cy,r,dx,dy,r2);return 1;}
            for(auto [p,q]:tg){ CHK(fabs(abs(p-o.c)-r)<T&&fabs(abs(q-o2.c)-r2)<T,"tg on");
                pt dir = (abs(q-p)>T)? q-p : (p-o.c)*pt(0,1);
                CHK(fabs(circles_detail::dot(p-o.c,dir))<1e-5&&fabs(circles_detail::dot(q-o2.c,dir))<1e-5,"tg perp");
                double s1=circles_detail::cross(dir,o.c-p), s2=circles_detail::cross(dir,o2.c-p);
                if(abs(q-p)>T){ if(!inner) CHK(s1*s2>-T,"outer side"); else CHK(s1*s2<T,"inner side"); } }
        }
        // circumcircle / incircle
        { pt A(R(-5,5),R(-5,5)),B(R(-5,5),R(-5,5)),C(R(-5,5),R(-5,5)); ll cr=(ll)circles_detail::cross(B-A,C-A);
          Circle c=circumcircle(A,B,C); if(cr==0) CHK(c.r==0,"cc collinear"); else { CHK(fabs(abs(A-c.c)-c.r)<T&&fabs(abs(B-c.c)-c.r)<T&&fabs(abs(C-c.c)-c.r)<T,"circum"); 
            Circle in=incircle(A,B,C); CHK(fabs(distLine(in.c,A,B)-in.r)<T&&fabs(distLine(in.c,B,C)-in.r)<T&&fabs(distLine(in.c,C,A)-in.r)<T,"incircle"); } }
        // MEC
        { int n=R(1,7); vector<pt> P(n); for(auto&p:P)p=pt(R(-5,5),R(-5,5));
          double best=1e18; auto ok=[&](Circle c){for(pt p:P) if(abs(p-c.c)>c.r+1e-7) return false; return true;};
          for(int i=0;i<n;i++){ if(ok(Circle(P[i],0))) best=min(best,0.0); for(int j=i+1;j<n;j++){ Circle c((P[i]+P[j])/2.0,abs(P[i]-P[j])/2); if(ok(c))best=min(best,c.r);
              for(int k=j+1;k<n;k++){ Circle c3=circumcircle(P[i],P[j],P[k]); if(c3.r>0&&ok(c3))best=min(best,c3.r);} } }
          Circle m=min_enclosing_circle(P); CHK(ok(m)&&fabs(m.r-best)<1e-6,"MEC"); }
        cases++;
    }
    printf("Circles OK %lld cases\n",cases);
}
