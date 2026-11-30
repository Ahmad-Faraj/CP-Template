#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Pisano_Period.cpp"
signed main(){
  long long cases=0;
  for(int m=1;m<=3000;m++){
    int a=0,b=1%m,k=0,ent=-1; do{int t=(a+b)%m;a=b;b=t;k++; if(ent<0&&a==0) ent=k;}while(!(a==0&&b==1%m));
    if(Pisano_Period::period(m)!=k){printf("period m=%lld got %lld exp %lld\n",m,Pisano_Period::period(m),k);return 1;}
    if(Pisano_Period::entry_point(m)!=ent){printf("entry m=%lld got %lld exp %lld\n",m,Pisano_Period::entry_point(m),ent);return 1;}
    int f0=0,f1=1%m; for(int n=0;n<60;n++){ if(Pisano_Period::fib(n,m)!=f0){printf("fib %lld %lld\n",n,m);return 1;} int t=(f0+f1)%m; f0=f1; f1=t; cases++;}
    cases+=2;
  }
  // big m: check property F(pi)=0,F(pi+1)=1
  mt19937_64 rng(3);
  for(int it=0;it<200;it++){int m=rng()%1000000000000LL+1; int p=Pisano_Period::period(m); auto [x,y]=Pisano_Period::fib_pair(p,m); if(x!=0||y!=1%m){printf("big %lld\n",m);return 1;} int e=Pisano_Period::entry_point(m); if(Pisano_Period::fib(e,m)!=0||p%e){puts("bigentry");return 1;} cases++;}
  for(int m: {999999999989LL, 1000000000000LL, 549755813888LL, 1LL}){int p=Pisano_Period::period(m); auto [x,y]=Pisano_Period::fib_pair(p,m); if(x!=0||y!=1%m){printf("lim %lld\n",m);return 1;} printf("m=%lld pi=%lld\n",m,p);}
  printf("pisano ok %lld\n",cases);
}
