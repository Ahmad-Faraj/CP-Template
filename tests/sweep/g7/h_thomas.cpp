#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Thomas_Algorithm.cpp"
using TA=Thomas_Algorithm;
int pw(int b,int e,int p){int r=1%p;b%=p;while(e){if(e&1)r=r*b%p;b=b*b%p;e>>=1;}return r;}
int detmod(vector<vector<int>> M,int p){int n=M.size(),d=1; for(int c=0;c<n;c++){int r=-1; for(int i=c;i<n;i++) if(M[i][c]){r=i;break;} if(r<0) return 0; if(r!=c){swap(M[r],M[c]); d=(p-d)%p;} d=d*M[c][c]%p; int iv=pw(M[c][c],p-2,p); for(int i=c+1;i<n;i++){int f=M[i][c]*iv%p; for(int j=c;j<n;j++) M[i][j]=((M[i][j]-f*M[c][j])%p+p)%p;}} return d;}
signed main(){
  mt19937_64 rng(29); long long cases=0, empt=0;
  for(int it=0;it<30000;it++){
    int n=1+rng()%8; int p = vector<int>{2,3,5,7,998244353,1000000007,2147483647}[rng()%7]; int R= p<10? p : 7;
    vector<int> a(n),b(n),c(n),d(n); for(int i=0;i<n;i++){a[i]=(int)(rng()%(2*R+1))-R; b[i]=(int)(rng()%(2*R+1))-R; c[i]=(int)(rng()%(2*R+1))-R; d[i]=(int)(rng()%(2*R+1))-R; if(rng()%5==0) {a[i]=(int)(rng()%p)-(int)(rng()%p);} }
    auto x=TA::solve_mod(a,b,c,d,p);
    auto nm=[&](int v){return ((v%p)+p)%p;};
    if(!x.empty()){ if((int)x.size()!=n){puts("size");return 1;} for(int i=0;i<n;i++){ __int128 s=(__int128)nm(b[i])*x[i]; if(i) s+=(__int128)nm(a[i])*x[i-1]; if(i+1<n) s+=(__int128)nm(c[i])*x[i+1]; if((int)(s%p)!=nm(d[i])){printf("bad sol it=%lld\n",it);return 1;} if(x[i]<0||x[i]>=p){puts("range");return 1;} } }
    else { // must have a zero leading principal minor
      bool zero=false; for(int k=1;k<=n;k++){ vector<vector<int>> M(k,vector<int>(k,0)); for(int i=0;i<k;i++){M[i][i]=nm(b[i]); if(i) M[i][i-1]=nm(a[i]); if(i+1<k) M[i][i+1]=nm(c[i]);} if(detmod(M,p)==0){zero=true;break;} }
      if(!zero){printf("spurious empty it=%lld\n",it);return 1;} empt++; }
    // reals, diagonally dominant
    vector<long double> A(n),B(n),C(n),D(n); for(int i=0;i<n;i++){A[i]=(long double)((int)(rng()%2001)-1000)/7; C[i]=(long double)((int)(rng()%2001)-1000)/7; B[i]=fabsl(A[i])+fabsl(C[i])+1+(rng()%100); if(rng()%2) B[i]=-B[i]; D[i]=(long double)((int)(rng()%200001)-100000);}
    auto y=TA::solve(A,B,C,D); if((int)y.size()!=n){puts("real empty");return 1;}
    for(int i=0;i<n;i++){ long double s=B[i]*y[i]+(i?A[i]*y[i-1]:0)+(i+1<n?C[i]*y[i+1]:0); if(fabsl(s-D[i])>1e-6L*(1+fabsl(D[i]))){printf("real resid it=%lld\n",it);return 1;} }
    cases+=2;
  }
  { int n=200000; vector<long double> A(n,-0.5),B(n,1),C(n,-0.5),D(n,1); B[0]=1;B[n-1]=1; auto y=TA::solve(A,B,C,D); if(y.empty()) puts("walk empty"); cases++; }
  printf("thomas ok %lld (empty %lld)\n",cases,empt);
}
