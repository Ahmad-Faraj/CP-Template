#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Simplex.cpp"
typedef vector<double> vd;
// vertex enumeration with box x_j <= BOX
double brute(const vector<vd>& A, const vd& b, const vd& c, double BOX, bool &feas){
  int m=A.size(), n=c.size(); vector<vd> R; vd rb;
  for(int i=0;i<m;i++){R.push_back(A[i]); rb.push_back(b[i]);}
  for(int j=0;j<n;j++){vd r(n,0); r[j]=-1; R.push_back(r); rb.push_back(0); vd r2(n,0); r2[j]=1; R.push_back(r2); rb.push_back(BOX);}
  int K=R.size(); double best=-1e18; feas=false;
  vector<int> sel(n);
  function<void(int,int)> rec=[&](int st,int d){
    if(d==n){ // solve
      vector<vd> M(n,vd(n+1)); for(int i=0;i<n;i++){for(int j=0;j<n;j++)M[i][j]=R[sel[i]][j]; M[i][n]=rb[sel[i]];}
      for(int col=0;col<n;col++){int p=-1; double bv=1e-9; for(int i=col;i<n;i++) if(fabs(M[i][col])>bv){bv=fabs(M[i][col]);p=i;} if(p<0) return; swap(M[p],M[col]); for(int i=0;i<n;i++) if(i!=col){double f=M[i][col]/M[col][col]; for(int j=col;j<=n;j++) M[i][j]-=f*M[col][j];}}
      vd x(n); for(int i=0;i<n;i++) x[i]=M[i][n]/M[i][i];
      for(int i=0;i<K;i++){double s=0; for(int j=0;j<n;j++) s+=R[i][j]*x[j]; if(s>rb[i]+1e-7) return;}
      feas=true; double v=0; for(int j=0;j<n;j++) v+=c[j]*x[j]; best=max(best,v); return; }
    for(int i=st;i<K;i++){sel[d]=i; rec(i+1,d+1);} };
  rec(0,0); return best;
}
signed main(){
  mt19937_64 rng(13); long long cases=0; int infe=0,unb=0,opt=0;
  for(int it=0;it<20000;it++){
    int n=1+rng()%3, m=1+rng()%4;
    vector<vd> A(m,vd(n)); vd b(m), c(n);
    for(auto&r:A) for(auto&x:r) x=(int)(rng()%7)-3; for(auto&x:b) x=(int)(rng()%9)-3; for(auto&x:c) x=(int)(rng()%7)-3;
    if(rng()%4==0){ A.push_back(A[0]); b.push_back(b[0]); m++; } // duplicate row
    bool f1,f2; double v1=brute(A,b,c,1000,f1), v2=brute(A,b,c,2000,f2);
    Simplex lp(A,b,c); vd x; double v=lp.solve(x);
    if(!f1){ if(v!=-Simplex::INF){printf("should be infeasible it=%lld got %f\n",it,v);return 1;} infe++; }
    else if(fabs(v1-v2)>1e-6){ if(v!=Simplex::INF){printf("should be unbounded it=%lld got %f\n",it,v);return 1;} unb++; }
    else { if(fabs(v-v1)>1e-6){printf("opt it=%lld got %f exp %f\n",it,v,v1);return 1;}
      double s=0; for(int j=0;j<n;j++){ if(x[j]<-1e-7){puts("neg x");return 1;} s+=c[j]*x[j]; } if(fabs(s-v)>1e-6){puts("x obj");return 1;}
      for(int i=0;i<m;i++){double t=0; for(int j=0;j<n;j++) t+=A[i][j]*x[j]; if(t>b[i]+1e-7){puts("x infeas");return 1;}} opt++; }
    cases++;
  }
  printf("simplex ok %lld (opt %lld, unbounded %lld, infeasible %lld)\n",cases,opt,unb,infe);
}
