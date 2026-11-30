#include "pre.h"
#include "09_Geometry/Dynamic_Convex_Hull.cpp"
mt19937_64 rng(21);
ll R(ll a, ll b){return a+(ll)(rng()%(unsigned long long)(b-a+1));}
vector<PT> hull(vector<PT> p){ sort(p.begin(),p.end()); p.erase(unique(p.begin(),p.end()),p.end()); int n=p.size(); if(n<=1) return p;
    vector<PT> h(2*n); int k=0; for(int i=0;i<n;i++){ while(k>=2&&cross(h[k-2],h[k-1],p[i])<=0)k--; h[k++]=p[i];}
    for(int i=n-2,t=k+1;i>=0;i--){ while(k>=t&&cross(h[k-2],h[k-1],p[i])<=0)k--; h[k++]=p[i];} h.resize(k-1); return h; }
bool on_seg(PT a,PT b,PT q){ return cross(a,b,q)==0 && min(a.x,b.x)<=q.x&&q.x<=max(a.x,b.x)&&min(a.y,b.y)<=q.y&&q.y<=max(a.y,b.y);}
bool brute_in(const vector<PT>&h, PT q){ int n=h.size(); if(n==0) return false; if(n==1) return h[0]==q; for(int i=0;i<n;i++) if(on_seg(h[i],h[(i+1)%n],q)) return true; if(n==2) return false; for(int i=0;i<n;i++) if(cross(h[i],h[(i+1)%n],q)<0) return false; return true; }
signed main(){
    int cases=0;
    for(int it=0;it<6000;it++){
        Dynamic_Convex_Hull H; vector<PT> pts; bool big=it%4==0; ll C=big?1000000000LL:5;
        int mode=R(0,3);
        for(int op=0;op<25;op++){
            int t=R(0,3);
            if(t==0||pts.empty()&&R(0,1)){ PT p(R(-C,C),R(-C,C)); if(mode==1)p.y=7; if(mode==2)p.x=-3; if(big&&R(0,1)) p=PT(R(0,1)?C:-C,R(0,1)?C:-C); H.add(p); pts.push_back(p); }
            auto h=hull(pts);
            PT q(R(-C,C),R(-C,C)); if(!h.empty()&&R(0,2)==0) q=h[R(0,h.size()-1)]; if(mode==1&&R(0,1)) q.y=7;
            if(H.contains(q)!=brute_in(h,q)){printf("FAIL contains it=%lld\n",it);return 1;}
            PT v(R(-C,C),R(-C,C)); if(R(0,3)==0) v.y=0; if(R(0,3)==0) v.x=0;
            ll e=LLONG_MIN; for(auto&p:pts) e=max(e,dot(p,v)); if(H.max_dot(v)!=e){printf("FAIL max_dot it=%lld v=(%lld,%lld) got %lld exp %lld\n",it,v.x,v.y,H.max_dot(v),e);return 1;}
            __int128 a=0; for(size_t i=0;i<h.size();i++) a+=(__int128)cross(h[i],h[(i+1)%h.size()]); if(H.area2()!=(ll)a){printf("FAIL area it=%lld\n",it);return 1;}
            auto P=H.points(); auto hs=h; 
            if(P.size()!=hs.size()){printf("FAIL points size %lld vs %lld\n",(ll)P.size(),(ll)hs.size());return 1;}
            if(!hs.empty()){ auto pos=find(P.begin(),P.end(),hs[0]); if(pos==P.end()){puts("FAIL points missing");return 1;} rotate(P.begin(),pos,P.end()); if(P!=hs){puts("FAIL points order");return 1;} }
            cases++;
        }
    }
    printf("Dynamic_Convex_Hull OK %lld checks\n",cases);
}
