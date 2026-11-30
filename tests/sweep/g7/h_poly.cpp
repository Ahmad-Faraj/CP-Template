#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Poly_Ops.cpp"
using P=Poly_Ops; using poly=vector<long long>; const int M=998244353;
mt19937_64 rng(7);
int R(int lo,int hi){return lo+(int)(rng()%(hi-lo+1));}
poly rnd(int n,bool small){poly a(n); for(auto&x:a) x= small? R(-3,3) : (int)(rng()%M) - (rng()%2? M:0); return a;}
poly nm(poly a){for(auto&x:a)x=(x%M+M)%M;return a;}
poly bmul(poly a,poly b,int n){a=nm(a);b=nm(b);poly c(n,0);for(int i=0;i<(int)a.size()&&i<n;i++)for(int j=0;j<(int)b.size()&&i+j<n;j++)c[i+j]=(c[i+j]+a[i]*b[j])%M;return c;}
poly pre(poly a,int n){a=nm(a);a.resize(n,0);return a;}
#define CHK(c,msg) if(!(c)){printf("FAIL %s it=%lld\n",msg,it);return 1;}
signed main(){
  long long cases=0;
  for(int it=0;it<3000;it++){
    bool small=rng()%2; int big = it%10==0; int na=big?R(0,160):R(0,8), nb=big?R(0,160):R(0,8), n=big?R(0,150):R(0,9);
    poly a=rnd(na,small), b=rnd(nb,small);
    // multiply
    poly c=P::multiply(a,b); if(na&&nb){CHK((int)c.size()==na+nb-1,"mulsz"); CHK(c==bmul(a,b,na+nb-1),"mul");} else CHK(c.empty(),"mulempty");
    // add/sub
    { poly s=P::add(a,b), d=P::sub(a,b); int L=max(na,nb); poly A=pre(a,L),B=pre(b,L); for(int i=0;i<L;i++){CHK(s[i]==(A[i]+B[i])%M,"add");CHK(d[i]==(A[i]-B[i]+M)%M,"sub");} CHK((int)s.size()==L,"addsz"); }
    // eval
    { int x=R(-5,5); if(rng()%3==0) x=rng()%M; int e=0,pw=1; poly A=nm(a); for(int i=0;i<na;i++){e=(e+A[i]*pw)%M;pw=pw*((x%M+M)%M)%M;} CHK(P::eval(a,x)==e,"eval"); }
    // derivative/integral
    { poly d=P::derivative(a); poly A=nm(a); CHK((int)d.size()==max(0LL,na-1),"dersz"); for(int i=1;i<na;i++) CHK(d[i-1]==A[i]*i%M,"der");
      poly g=P::integral(a); CHK((int)g.size()==na+1 && g[0]==0,"intsz"); poly dg=P::derivative(g); CHK(pre(dg,na)==A,"int"); }
    // inverse
    { poly f=a; if(f.empty()) f={1}; if(nm(f)[0]==0) f[0]=R(1,5); poly iv=P::inverse(f,n); CHK((int)iv.size()==n,"invsz"); poly one(n,0); if(n) one[0]=1; CHK(bmul(f,iv,n)==one,"inv"); }
    // log/exp
    { poly f=a; if(f.empty()) f={1}; f[0]=1+M*R(-1,1); poly l=P::log(f,n); CHK((int)l.size()==n,"logsz");
      // brute: f * l' = f' mod x^(n-1)
      if(n>=1){ CHK(l[0]==0,"log0"); poly lhs=bmul(pre(f,n),P::derivative(l),n-1), rhs=pre(P::derivative(pre(f,n)),n-1); CHK(lhs==rhs,"log"); }
      poly g=a; if(g.empty()) g={0}; g[0]=M*R(-1,1); poly e=P::exp(g,n); CHK((int)e.size()==n,"expsz");
      if(n>=1){ CHK(e[0]==1,"exp0"); poly lhs=pre(P::derivative(e),n-1), rhs=bmul(P::derivative(pre(g,n)),e,n-1); CHK(lhs==rhs,"exp"); } }
    // pow
    { int k; int t=rng()%4; if(t==0)k=0; else if(t==1) k=R(1,6); else if(t==2) k=rng()%(long long)1e18; else k=R(1,40);
      poly f=a; if(rng()%3==0 && na){ int z=R(0,na); for(int i=0;i<z;i++) f[i]=0; }
      poly p=P::pow(f,k,n); CHK((int)p.size()==n,"powsz");
      poly r(n,0); if(n) r[0]=1; poly base=pre(f,n); int kk=k; while(kk){ if(kk&1) r=bmul(r,base,n); base=bmul(base,base,n); kk>>=1; }
      if(n && k==0) {} CHK(p==r,"pow"); }
    // sqrt
    { poly h=rnd(R(0,10),small); poly f; if(rng()%2){ f=P::multiply(h,h); } else f=a;
      poly g=P::sqrt(f,n);
      if(!g.empty()||n==0){ {} CHK((int)g.size()==n,"sqrtsz"); CHK(bmul(g,g,n)==pre(f,n),"sqrt"); }
      else { // verify no sqrt: first nonzero index odd or non-residue
        poly F=pre(f,n); int i=0; while(i<n&&F[i]==0)i++; CHK(i<n,"sqrt-zero");
        CHK((i&1) || P::power(F[i],(M-1)/2)!=1,"sqrt-missed"); } }
    // divmod
    { poly bb=b; poly B=nm(bb); while(!B.empty()&&B.back()==0)B.pop_back(); if(!B.empty()){ auto [q,r]=P::divmod(a,b);
        CHK(r.size()<B.size(),"degr"); CHK(q.empty()||q.back()!=0,"trimq"); CHK(r.empty()||r.back()!=0,"trimr");
        poly qb=P::multiply(q,B); poly s=P::add(qb,r); poly A=nm(a); while(!A.empty()&&A.back()==0)A.pop_back(); while(!s.empty()&&s.back()==0)s.pop_back(); CHK(s==A,"divmod"); } }
    // evaluate / interpolate
    { int m=big?R(0,140):R(0,8); poly xs; set<int> used; while((int)xs.size()<m){int x=R(-20,1000); if(rng()%5==0)x=rng()%M; int xm=(x%M+M)%M; if(used.count(xm))continue; used.insert(xm); xs.push_back(x);}
      poly ev=P::evaluate(a,xs); CHK((int)ev.size()==m,"evsz"); for(int i=0;i<m;i++) CHK(ev[i]==P::eval(a,xs[i]),"evaluate");
      poly ys=rnd(m,small); poly ip=P::interpolate(xs,ys); CHK((int)ip.size()==m,"ipsz"); for(int i=0;i<m;i++) CHK(P::eval(ip,xs[i])==(ys[i]%M+M)%M,"interp"); }
    // taylor
    { int c0=R(-5,5); if(rng()%3==0)c0=rng()%M; poly t=P::taylor_shift(a,c0); CHK((int)t.size()==na,"tsz");
      for(int x=0;x<5;x++) CHK(P::eval(t,x)==P::eval(a,x+c0),"taylor"); }
    // sqrt_mod
    { int v=R(-5,5); if(rng()%2) v=rng()%M; int s=P::sqrt_mod(v); int vm=(v%M+M)%M; if(s<0){ CHK(P::power(vm,(M-1)/2)==M-1,"sqrtmod-miss") } else { CHK(s*s%M==vm,"sqrtmod") } }
    cases+=14;
  }
  printf("poly ok %lld\n",cases);
}
