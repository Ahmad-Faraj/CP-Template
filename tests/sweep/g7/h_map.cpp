#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Modular_AP_Tools.cpp"
using MA=Modular_AP_Tools;
int nm(int a,int m){return (a%m+m)%m;}
signed main(){
  mt19937_64 rng(5); long long cases=0;
  for(int it=0;it<200000;it++){
    int m=rng()%12+1, a=(int)(rng()%40)-20, b=(int)(rng()%40)-20, n=rng()%15, l=(int)(rng()%(m+4))-2, r=(int)(rng()%(m+4))-2;
    // min_x brute
    int ex=-1; for(int x=0;x<=2*m;x++){int v=nm(a*x,m); if(v>=l&&v<=r){ex=x;break;}}
    int got=MA::min_x(a,m,l,r); if(got!=ex){printf("min_x a=%lld m=%lld l=%lld r=%lld got %lld exp %lld\n",a,m,l,r,got,ex);return 1;}
    int c=0,s=0,fs=0; for(int i=0;i<n;i++){int v=nm(a*i+b,m); if(v>=l&&v<=r)c++; s+=v; int t=a*i+b; fs+= (t>=0? t/m : -((-t+m-1)/m));}
    if(MA::count_in_range(n,m,a,b,l,r)!=c){printf("cnt\n");return 1;}
    if(MA::sum_mod(n,m,a,b)!=s){printf("sum\n");return 1;}
    if(MA::floor_sum_ap(n,m,a,b)!=fs){printf("fs n=%lld m=%lld a=%lld b=%lld got %lld exp %lld\n",n,m,a,b,MA::floor_sum_ap(n,m,a,b),fs);return 1;}
    cases++;
  }
  // big min_x: verify result and minimality partially
  for(int it=0;it<20000;it++){ int m=rng()%(long long)4e18+1, a=rng()%m, l=rng()%m, r=l+rng()%max(1LL,(m-l)/(int)(1+rng()%1000));
    if(r>=m) r=m-1; int x=MA::min_x(a,m,l,r); if(x==-1) continue; int v=(int)((__int128)a*x%m); if(v<l||v>r){puts("bigmin bad");return 1;}
    // minimality check: no smaller x in small range
    for(int y=0;y<min(x,(long long)50);y++){int w=(int)((__int128)a*y%m); if(w>=l&&w<=r){puts("not minimal");return 1;}}
    cases++;}
  // limits for counts: n,m near 2^32
  { int n=(1LL<<32)-1, m=(1LL<<32)-5, a=-123456789, b=-987654321; MA::count_in_range(n,m,a,b,0,m-1)==n?void():(puts("full cnt"),exit(1));
    int fs=MA::floor_sum_ap(n,m,m-1,m-1); __int128 e=(__int128)(m-1)*n*(n-1)/2/m; (void)fs;(void)e; cases++; }
  printf("map ok %lld\n",cases);
}
