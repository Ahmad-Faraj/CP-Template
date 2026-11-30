#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Lucas.cpp"
signed main(){
  // exact C table up to 60 via __int128? use big table mod each m: Pascal mod m
  long long cases=0;
  int ps[]={2,3,5,7,11,13};
  for(int p:ps){ Lucas L(p);
    vector<vector<int>> C(80, vector<int>(80,0));
    for(int i=0;i<80;i++){C[i][0]=1%p;for(int j=1;j<=i;j++)C[i][j]=(C[i-1][j-1]+(j<=i-1?C[i-1][j]:0))%p;}
    for(int n=0;n<80;n++)for(int r=-2;r<=n+3;r++){int e=(r<0||r>n)?0:C[n][r]; if(L.ncr(n,r)!=e){printf("Lucas p=%lld n=%lld r=%lld got %lld exp %lld\n",p,n,r,L.ncr(n,r),e);return 1;}cases++;}
  }
  for(int m=1;m<=400;m++){ Binom_Mod B(m);
    vector<vector<int>> C(70, vector<int>(70,0));
    for(int i=0;i<70;i++){C[i][0]=1%m;for(int j=1;j<=i;j++)C[i][j]=(C[i-1][j-1]+(j<=i-1?C[i-1][j]:0))%m;}
    for(int n=0;n<70;n++)for(int r=-1;r<=n+2;r++){int e=(r<0||r>n)?0:C[n][r]; if(B.ncr(n,r)!=e){printf("Binom m=%lld n=%lld r=%lld got %lld exp %lld\n",m,n,r,B.ncr(n,r),e);return 1;}cases++;}
  }
  // big n: compare Lucas vs Binom_Mod for prime p, and Binom composite vs CRT of Lucas
  mt19937_64 rng(1);
  for(int it=0;it<3000;it++){ int n=rng()%(long long)1e18, r=rng()%(n+1);
    Lucas L7(7), L11(11), L13(13); Binom_Mod B(1001);
    int a=B.ncr(n,r); if(a%7!=L7.ncr(n,r)||a%11!=L11.ncr(n,r)||a%13!=L13.ncr(n,r)){puts("big mismatch");return 1;} cases++;}
  { Binom_Mod B(1000000); Binom_Mod B2(1<<20); Binom_Mod B3(999983);Lucas L(999983);
    for(int it=0;it<300;it++){int n=rng()%(long long)1e18,r=rng()%(n+1); if(B3.ncr(n,r)!=L.ncr(n,r)){puts("p big mismatch");return 1;} B.ncr(n,r);B2.ncr(n,r);cases++;}}
  printf("lucas ok %lld\n",cases);
}
