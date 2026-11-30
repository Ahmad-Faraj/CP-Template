#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Sum_Of_Two_Squares.cpp"
using SQ=Sum_Of_Two_Squares;
signed main(){
  long long cases=0; const int L=20000;
  vector<int> ms(L+1,9); // min squares by dp
  ms[0]=0; for(int i=1;i<=L;i++) for(int j=1;j*j<=i;j++) ms[i]=min(ms[i],ms[i-j*j]+1);
  for(int n=0;n<=L;n++){
    int r=0; vector<pair<int,int>> all; for(int a=-150;a<=150;a++) for(int b=-150;b<=150;b++) if(a*a+b*b==n) r++;
    for(int b=0;2*b*b<=n;b++){int a=SQ::isq(n-b*b); if(a*a==n-b*b) all.push_back({a,b});}
    if(SQ::r2(n)!=r){printf("r2 %lld got %lld exp %lld\n",n,SQ::r2(n),r);return 1;}
    auto t=SQ::two_squares(n); if(r==0){ if(t.first!=-1){puts("two -1");return 1;} } else if(t.first*t.first+t.second*t.second!=n||t.first<t.second||t.second<0){printf("two %lld\n",n);return 1;}
    if(SQ::all_two_squares(n)!=all){printf("all %lld\n",n);return 1;}
    bool p3 = ms[n]<=3; if(SQ::three_squares_possible(n)!=p3){printf("3sq %lld\n",n);return 1;}
    if(SQ::min_squares(n)!=ms[n]){printf("min %lld\n",n);return 1;}
    auto f=SQ::four_squares(n); int s=0; for(int x:f){ if(x<0){puts("neg4");return 1;} s+=x*x;} if(s!=n){printf("four %lld\n",n);return 1;}
    bool isp=n>=2; for(int d=2;d*d<=n;d++) if(n%d==0) isp=false; if(SQ::prime(n)!=isp){printf("prime %lld\n",n);return 1;}
    if(isp){ auto pr=SQ::prime_two_squares(n); if(n==2||n%4==1){ if(pr.first*pr.first+pr.second*pr.second!=n||pr.first<pr.second){printf("p2s %lld\n",n);return 1;} } else if(pr.first!=-1){puts("p2s -1");return 1;} }
    cases+=7;
  }
  mt19937_64 rng(23);
  for(int it=0;it<3000;it++){ int n=rng()%(long long)1e18+1; if(it%3==0) n=(long long)1e18-it; auto f=SQ::four_squares(n); __int128 s=0; for(int x:f) s+=(__int128)x*x; if(s!=n||f[0]<0){printf("big4 %lld\n",n);return 1;}
    int p; do{ p=rng()%(long long)1e18; p=p/4*4+1; }while(!SQ::prime(p)); auto pr=SQ::prime_two_squares(p); if((__int128)pr.first*pr.first+(__int128)pr.second*pr.second!=p){puts("bigp");return 1;} cases+=2; }
  for(int it=0;it<300;it++){ int n=rng()%10000000000000LL+1; auto t=SQ::two_squares(n); int r=SQ::r2(n); if(r==0? t.first!=-1 : (__int128)t.first*t.first+(__int128)t.second*t.second!=n){printf("big2 %lld\n",n);return 1;} cases++; }
  printf("s2s ok %lld\n",cases);
}
