#include "pre.h"
#include "09_Geometry/Pick_And_Lattice.cpp"
mt19937_64 rng(26);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
bool onSeg(PT a,PT b,PT p){ return cross(a,b,p)==0 && dot(p-a,p-b)<=0; }
signed main(){
    int cases=0;
    for(int it=0;it<6000;it++){
        // random simple polygon: star-shaped by angle sort around a center, small coords
        int n=R(3,8); vector<PT> p; set<pair<ll,ll>> used;
        while((int)p.size()<n){ PT q(R(-5,5),R(-5,5)); if(q==PT(0,0)||used.count({q.x,q.y})) continue; used.insert({q.x,q.y}); p.push_back(q); }
        sort(p.begin(),p.end(),[](PT a,PT b){ auto h=[](PT q){return q.y<0||(q.y==0&&q.x<0);}; if(h(a)!=h(b)) return h(a)<h(b); ll c=cross(a,b); if(c!=0) return c>0; return norm2(a)<norm2(b);});
        // reject if not simple (consecutive collinear through origin ok) : check non-adjacent edge intersections and zero area
        bool simple=true; auto inter=[&](PT a,PT b,PT c,PT d){ auto sg=[](ll v){return (v>0)-(v<0);}; if(max(min(a.x,b.x),min(c.x,d.x))>min(max(a.x,b.x),max(c.x,d.x))) return false; if(max(min(a.y,b.y),min(c.y,d.y))>min(max(a.y,b.y),max(c.y,d.y))) return false; return sg(cross(a,b,c))*sg(cross(a,b,d))<=0 && sg(cross(c,d,a))*sg(cross(c,d,b))<=0; };
        for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){ if(j==i+1||(i==0&&j==n-1)) continue; if(inter(p[i],p[(i+1)%n],p[j],p[(j+1)%n])) simple=false; }
        for(int i=0;i<n;i++){ PT a=p[i],b=p[(i+1)%n],c=p[(i+2)%n]; if(cross(a,b,c)==0 && dot(a-b,c-b)>0) simple=false; }
        if(!simple) continue;
        if(R(0,1)) reverse(p.begin(),p.end());
        ll B=0,I=0; for(ll x=-6;x<=6;x++)for(ll y=-6;y<=6;y++){ PT q(x,y); bool on=false; for(int i=0;i<n;i++) if(onSeg(p[i],p[(i+1)%n],q)) on=true; if(on){B++;continue;}
            // ray casting
            bool in=false; for(int i=0;i<n;i++){ PT a=p[i],b=p[(i+1)%n]; if((a.y>y)!=(b.y>y)){ long double xi=a.x+(long double)(y-a.y)*(b.x-a.x)/(b.y-a.y); if(xi>x) in=!in; } } I+=in; }
        ll A2=0; for(int i=0;i<n;i++) A2+=cross(p[i],p[(i+1)%n]); A2=llabs(A2);
        if(area2(p)!=A2||boundary_points(p)!=B||interior_points(p)!=I){printf("FAIL it=%lld A2 %lld/%lld B %lld/%lld I %lld/%lld\n",it,area2(p),A2,boundary_points(p),B,interior_points(p),I);return 1;}
        PT a(R(-5,5),R(-5,5)),b(R(-5,5),R(-5,5)); ll k=0; for(ll x=-5;x<=5;x++)for(ll y=-5;y<=5;y++) k+=onSeg(a,b,PT(x,y)); if(lattice_on_segment(a,b)!=k){puts("FAIL seg");return 1;}
        cases++;
    }
    // 1e9 coordinates
    ll C=1000000000;
    vector<PT> sq={PT(-C,-C),PT(C,-C),PT(C,C),PT(-C,C)};
    if(area2(sq)!=8000000000000000000LL){puts("FAIL big area");return 1;}
    if(boundary_points(sq)!=8*C||interior_points(sq)!=(2*C-1)*(2*C-1)){puts("FAIL big pick");return 1;}
    // a polygon whose shoelace partial sums exceed ll: comb going far right/left
    vector<PT> zz={PT(-C,-C),PT(C,-C),PT(C,C),PT(-C+1,C),PT(-C+1,-C+1),PT(-C,-C+1)}; // L-shaped-ish
    printf("zz area2=%lld\n",area2(zz)); cases++;
    vector<PT> big2={PT(C,C),PT(-C,C),PT(-C,-C),PT(C,-C)};
    for(int r=0;r<4;r++){ rotate(big2.begin(),big2.begin()+1,big2.end()); if(area2(big2)!=8000000000000000000LL){puts("FAIL big rot");return 1;} }
    printf("Pick_And_Lattice OK %lld cases\n",cases);
}
