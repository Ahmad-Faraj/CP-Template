#include "pre.h"
#include "09_Geometry/Onion_Layers.cpp"
mt19937_64 rng(25);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
// brute: p is a hull VERTEX of set S iff p not in convex hull of S \ {copies of p}; on boundary iff not strictly inside
bool inTri(PT a,PT b,PT c,PT p,bool strict){ ll c1=cross(a,b,p),c2=cross(b,c,p),c3=cross(c,a,p); if(cross(a,b,c)<0){c1=-c1;c2=-c2;c3=-c3;} if(strict) return c1>0&&c2>0&&c3>0; return c1>=0&&c2>=0&&c3>=0; }
bool onSeg(PT a,PT b,PT p){ return cross(a,b,p)==0 && dot(p-a,p-b)<=0; }
signed main(){
    int cases=0;
    for(int it=0;it<5000;it++){
        int n=R(1,10); ll C= it%5==0?1000000000LL:3; vector<PT> p(n); for(auto&q:p) q=PT(R(-C,C),R(-C,C));
        if(it%7==0) for(auto&q:p) q.y= C==3? q.x*2-1 : -q.x;
        if(C>3 && R(0,1)) for(auto&q:p) q=PT(R(0,1)?C:-C,R(0,1)?C:-C);
        for(int we=0;we<2;we++){
            vector<int> e(n,-1); vector<int> alive(n); iota(alive.begin(),alive.end(),0);
            for(int cur=0;!alive.empty();cur++){
                vector<int> rest;
                for(int id:alive){ PT q=p[id]; bool interior=false, nonvertex=false;
                    // non-vertex: inside or on boundary of hull of other distinct points (not equal to q)
                    vector<PT> o; for(int j:alive) if(!(p[j]==q)) o.push_back(p[j]);
                    int m=o.size();
                    for(int a=0;a<m;a++)for(int b=0;b<m;b++){ if(onSeg(o[a],o[b],q)&&!(o[a]==o[b])) nonvertex=true; for(int c=0;c<m;c++){ if(cross(o[a],o[b],o[c])!=0 && inTri(o[a],o[b],o[c],q,false)) nonvertex=true; if(cross(o[a],o[b],o[c])!=0 && inTri(o[a],o[b],o[c],q,true)) interior=true; } }
                    // strictly interior of the hull also if strictly inside a segment interior of a non-degenerate hull... handle: point on segment between two others that is not on boundary: covered by triangle strict? not when on a diagonal; use: q interior iff exists triangle containing q non-strictly and q not on hull boundary
                    bool bnd=false; { vector<PT> A; for(int j:alive) A.push_back(p[j]); bool col=true; for(auto&x:A)for(auto&y:A) if(cross(A[0],x,y)!=0) col=false;
                        if(col) bnd=true; else for(auto&a:A)for(auto&b:A){ if(a==b) continue; bool side=true; for(auto&x:A) if(cross(a,b,x)<0) side=false; if(side&&onSeg(a,b,q)) bnd=true; } }
                    (void)interior; bool peel = we? bnd : !nonvertex;
                    if(peel) e[id]=cur; else rest.push_back(id); }
                alive=rest;
            }
            auto g=onion_layers(p,we);
            if(g!=e){printf("FAIL it=%lld we=%lld n=%lld\n",it,we,n); for(auto&q:p)printf("(%lld,%lld) ",q.x,q.y); puts(""); for(int x:e)printf("%lld ",x); puts(""); for(int x:g)printf("%lld ",x); puts(""); return 1;}
            cases++;
        }
    }
    printf("Onion_Layers OK %lld cases\n",cases);
}
