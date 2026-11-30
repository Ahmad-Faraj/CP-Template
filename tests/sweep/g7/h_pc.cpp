#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Prime_Counting.cpp"
signed main(){
  const int N=5000; vector<int> isp(N+1,1); isp[0]=isp[1]=0; for(int i=2;i<=N;i++) if(isp[i]) for(int j=2*i;j<=N;j+=i) isp[j]=0;
  vector<int> c(N+1,0), s(N+1,0); for(int i=1;i<=N;i++){c[i]=c[i-1]+isp[i]; s[i]=s[i-1]+(isp[i]?i:0);}
  long long cases=0;
  for(int n=0;n<=N;n++) for(int md: {1000000007LL, 1LL, 2LL, 7LL}){
    Prime_Counting pc(n,true,md);
    for(int i=1;i<=n;i=n/(n/i)+1){int v=n/i; if(pc.pi(v)!=c[v]||pc.prime_sum(v)!=s[v]%md){printf("n=%lld v=%lld md=%lld\n",n,v,md);return 1;} cases++;}
    if(pc.pi(0)!=0||pc.pi(1)!=0) return 1;
    if(n>=4) for(int v=0;v*v<=n;v++) if(pc.pi(v)!=c[v]) {puts("small v");return 1;}
    if(md!=1000000007LL && n>500) break;
  }
  Prime_Counting a(100000000000LL); if(a.pi(100000000000LL)!=4118054813LL){puts("1e11");return 1;}
  Prime_Counting b(1000000000LL,true,(long long)4e18); if(b.prime_sum(1000000000LL)!=24739512092254535LL){puts("sum1e9");return 1;}
  Prime_Counting cc(0); Prime_Counting d(1,true);
  printf("pc ok %lld\n",cases+2);
}
