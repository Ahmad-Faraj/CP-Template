#include "pre.h"
#include "09_Geometry/Triangle_Tools.cpp"
mt19937_64 rng(29);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
using T=Triangle_Tools; using P=T::P; using ld=long double;
#define CHK(c,msg) do{ if(!(c)){printf("FAIL %s it=%lld\n",msg,it);return 1;} }while(0)
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        ll a=R(1,8),b=R(1,8),c=R(1,8);
        CHK(T::valid(a,b,c)==(a+b>c&&b+c>a&&a+c>b),"valid");
        CHK(T::valid((ld)a,(ld)b,(ld)c)==T::valid(a,b,c),"valid ld");
        int st= a==b&&b==c?2:(a==b||b==c||a==c)?1:0; CHK(T::side_type(a,b,c)==st,"side_type");
        { ll s[3]={a,b,c}; sort(s,s+3); ll l=s[2]*s[2], r=s[0]*s[0]+s[1]*s[1]; int e= l<r?0: l==r?1:2; CHK(T::angle_type(a*a,b*b,c*c)==e,"angle_type"); }
        if(T::valid(a,b,c)){ ld s=(a+b+c)/2.0L; ld h=sqrtl(s*(s-a)*(s-b)*(s-c)); CHK(fabsl(T::heron(a,b,c)-h)<1e-9L,"heron");
            ld A=T::angle_from_sides(a,b,c); CHK(fabsl(T::side_from_angle(b,c,A)-a)<1e-9L,"law of cos");
            ld B=T::angle_from_sides(b,c,a), C=T::angle_from_sides(c,a,b); CHK(fabsl(A+B+C-acosl(-1))<1e-9L,"angle sum"); }
        else CHK(T::heron(a,b,c)==0,"heron degenerate");
        P A(R(-5,5),R(-5,5)),B(R(-5,5),R(-5,5)),C(R(-5,5),R(-5,5));
        ld cr=T::cross(B-A,C-A); CHK(fabsl(T::area(A,B,C)-fabsl(cr)/2)<1e-12L,"area");
        P g=T::centroid(A,B,C); CHK(abs(g*(ld)3-A-B-C)<1e-12L,"centroid");
        if(cr!=0){ P o=T::circumcenter(A,B,C); CHK(fabsl(abs(o-A)-abs(o-B))<1e-9L&&fabsl(abs(o-A)-abs(o-C))<1e-9L,"circumcenter"); CHK(fabsl(T::circumradius(A,B,C)-abs(o-A))<1e-12L,"circumradius");
            P I=T::incenter(A,B,C); ld r=T::inradius(A,B,C); auto dl=[&](P p,P u,P v){return fabsl(T::cross(v-u,p-u))/abs(v-u);};
            CHK(fabsl(dl(I,A,B)-r)<1e-9L&&fabsl(dl(I,B,C)-r)<1e-9L&&fabsl(dl(I,C,A)-r)<1e-9L,"incircle");
            P H=T::orthocenter(A,B,C); auto dt=[](P u,P v){return (conj(u)*v).real();};
            CHK(fabsl(dt(H-A,C-B))<1e-8L&&fabsl(dt(H-B,C-A))<1e-8L,"orthocenter"); }
        // third vertex
        { P p(R(-5,5),R(-5,5)),q(R(-5,5),R(-5,5)); ld ra=R(1,6),rb=R(1,6); auto v=T::third_vertex(p,ra,q,rb);
          ll D=(ll)norm(q-p); int e; if(D==0) e=0; else { ll s=(ll)((ra+rb)*(ra+rb)), d=(ll)((ra-rb)*(ra-rb)); e= D>s||D<d?0: (D==s||D==d)?1:2; }
          CHK((int)v.size()==e,"third count"); for(P x:v) CHK(fabsl(abs(x-p)-ra)<1e-9L&&fabsl(abs(x-q)-rb)<1e-9L,"third pt"); }
        cases++;
    }
    printf("Triangle_Tools OK %lld cases\n",cases);
}
