#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Pell.cpp"
using u128=unsigned __int128;
signed main(){
  long long cases=0;
  for(int D=-3;D<=1500;D++){
    auto [ok,x,y]=Pell::fundamental(D); auto [ok2,x2,y2]=Pell::fundamental_neg(D);
    int s=Pell::isq(max(D,0LL)); bool sq = D>=0 && s*s==D;
    if(D<=0||sq){ if(ok||ok2){printf("should fail D=%lld\n",D);return 1;} cases++; continue;}
    // brute minimal y up to 2e6
    int by=-1,bny=-1; for(int yy=1;yy<=30000 && (by<0||bny<0);yy++){ __int128 t=(__int128)D*yy*yy; int r=Pell::isq((long long)min<__int128>(t+1,(__int128)4e18)); 
      if(t+1<(__int128)4e18){ if((__int128)r*r==t+1 && by<0) by=yy; }
      if(bny<0 && t-1<(__int128)4e18){int r2=Pell::isq((long long)(t-1)); if((__int128)r2*r2==t-1) bny=yy;} }
    if(ok){ if(x*x - (u128)D*y*y != 1){printf("bad sol D=%lld\n",D);return 1;} if(by>=0 && (u128)by!=y){printf("not minimal D=%lld\n",D);return 1;} }
    else if(by>=0){printf("missed D=%lld\n",D);return 1;}
    if(ok2){ if((u128)D*y2*y2 - x2*x2 != 1){printf("bad neg D=%lld\n",D);return 1;} if(bny>=0 && (u128)bny!=y2){printf("neg not min D=%lld\n",D);return 1;} }
    else if(bny>=0){printf("neg missed D=%lld y=%lld\n",D,bny);return 1;}
    if(ok){auto [nx,ny]=Pell::next(x,y,x,y,D); if(nx < (u128)1<<62 && nx*nx-(u128)D*ny*ny!=1){puts("next");return 1;}}
    cases++;
  }
  auto [o,x,y]=Pell::fundamental(61); if(!o||Pell::to_string(x)!="1766319049"||Pell::to_string(y)!="226153980"){puts("61");return 1;}
  if(Pell::to_string(0)!="0") return 1;
  // big D near limits
  for(int D: {999999999999LL, 1000000000000000000LL-1, 1000000000000000000LL, 4611686018427387903LL}){ auto [o2,x2,y2]=Pell::fundamental(D); if(o2 && x2*x2-(u128)D*y2*y2!=1){printf("bigD %lld\n",D);return 1;} printf("D=%lld ok=%d period=%lld\n",D,(int)o2,Pell::period(D)); }
  printf("pell ok %lld\n",cases);
}
