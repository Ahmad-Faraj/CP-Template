#include "pre.h"
#include "09_Geometry/Point_Location.cpp"
mt19937_64 rng(27);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
bool onSeg(PT a,PT b,PT p){ __int128 c=(__int128)(b.x-a.x)*(p.y-a.y)-(__int128)(b.y-a.y)*(p.x-a.x); return c==0 && min(a.x,b.x)<=p.x&&p.x<=max(a.x,b.x)&&min(a.y,b.y)<=p.y&&p.y<=max(a.y,b.y); }
bool inPoly(const vector<PT>&p, PT q){ bool in=false; int n=p.size(); for(int i=0;i<n;i++){ PT a=p[i],b=p[(i+1)%n]; if((a.y>q.y)!=(b.y>q.y)){ // x of crossing > q.x ?
      __int128 lhs=(__int128)(q.x-a.x)*(b.y-a.y), rhs=(__int128)(q.y-a.y)*(b.x-a.x); bool right = (b.y>a.y)? rhs>lhs : rhs<lhs; if(right) in=!in; } } return in; }
signed main(){
    int cases=0;
    for(int it=0;it<4000;it++){
        bool big=it%4==0; int GX=R(1,4),GY=R(1,4);
        auto cuts=[&](int g){ set<ll> s; while((int)s.size()<g+1) s.insert(big? R(-1000000000LL,1000000000LL) : R(-5,5)); return vector<ll>(s.begin(),s.end()); };
        auto xs=cuts(GX), ys=cuts(GY);
        vector<pair<vector<PT>,int>> polys; int nid=0;
        for(int i=0;i<GX;i++)for(int j=0;j<GY;j++){ int t=R(0,3); PT a(xs[i],ys[j]),b(xs[i+1],ys[j]),c(xs[i+1],ys[j+1]),d(xs[i],ys[j+1]);
            if(t==1) polys.push_back({{a,b,c,d},nid++});
            if(t==2){ polys.push_back({{a,b,c},nid++}); polys.push_back({{a,c,d},nid++}); }
            if(t==3){ polys.push_back({{a,b,d},nid++}); if(R(0,1)) polys.push_back({{b,c,d},nid++}); } }
        Point_Location pl; for(auto&[p,id]:polys){ auto q=p; if(R(0,1)) reverse(q.begin(),q.end()); rotate(q.begin(),q.begin()+R(0,q.size()-1),q.end()); pl.add_polygon(q,id); }
        vector<PT> qs; for(int t=0;t<12;t++){ int m=R(0,3); PT q;
            if(m==0) q=PT(xs[R(0,GX)],ys[R(0,GY)]); else if(m==1&&!polys.empty()){ auto&pp=polys[R(0,polys.size()-1)].first; PT a=pp[R(0,pp.size()-1)], b=pp[R(0,pp.size()-1)]; q= ((a.x+b.x)%2==0&&(a.y+b.y)%2==0)? PT((a.x+b.x)/2,(a.y+b.y)/2) : a; }
            else q= big? PT(R(-1000000000LL,1000000000LL),R(-1000000000LL,1000000000LL)) : PT(R(-6,6),R(-6,6));
            if(m==3) q=PT(xs[R(0,GX)], big? R(-1000000000LL,1000000000LL):R(-6,6));
            qs.push_back(q); }
        auto res=pl.locate(qs);
        for(size_t k=0;k<qs.size();k++){ PT q=qs[k]; bool on=false; for(auto&[p,id]:polys) for(size_t i=0;i<p.size();i++) if(onSeg(p[i],p[(i+1)%p.size()],q)) on=true;
            int face=-1; if(!on) for(auto&[p,id]:polys) if(inPoly(p,q)) face=id;
            auto r=res[k];
            if(r.on_edge!=on){printf("FAIL on_edge it=%lld q=(%lld,%lld) got %lld exp %lld\n",it,q.x,q.y,(ll)r.on_edge,(ll)on);return 1;}
            if(on){ auto&s=pl.segs[r.seg]; if(!onSeg(s.l,s.r,q)||r.face!=s.above){puts("FAIL on seg");return 1;} }
            else if(r.face!=face){printf("FAIL face it=%lld q=(%lld,%lld) got %lld exp %lld seg %lld\n",it,q.x,q.y,r.face,face,r.seg);return 1;}
            cases++; }
    }
    printf("Point_Location OK %lld queries\n",cases);
}
