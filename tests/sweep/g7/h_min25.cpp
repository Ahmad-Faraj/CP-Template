#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Min_25_Sieve.cpp"
signed main(){
  const int N=3000; vector<int> phi(N+1),d(N+1),sg(N+1),mu2(N+1),isp(N+1,1); isp[0]=isp[1]=0;
  for(int i=2;i<=N;i++) if(isp[i]) for(int j=2*i;j<=N;j+=i) isp[j]=0;
  for(int i=1;i<=N;i++){int x=i,ph=i,dd=1,s=1,m2=1; for(int p=2;p*p<=x;p++) if(x%p==0){int e=0,pe=1,ss=1;while(x%p==0)x/=p,e++,pe*=p,ss+=pe; ph=ph/p*(p-1);dd*=e+1;s*=ss;if(e>1)m2=0;} if(x>1){ph=ph/x*(x-1);dd*=2;s*=1+x;} phi[i]=ph;d[i]=dd;sg[i]=s;mu2[i]=m2;}
  long long cases=0;
  int mods[]={0,1,2,7,1000000007};
  for(int n=1;n<=N;n+= (n<200?1:37)) for(int md:mods){
    auto R=[&](__int128 v)->int{ if(!md) return (int)(unsigned long long)v; return (int)(((v%md)+md)%md);};
    Min_25_Sieve s3(n,3,md);
    // prime sums for each v = n/i
    for(int i=1;i<=n;i=n/(n/i)+1){int v=n/i; __int128 c[4]={0,0,0,0}; for(int p=2;p<=v;p++) if(isp[p]){ __int128 pk=1; for(int k=0;k<4;k++){c[k]+=pk;pk*=p;}}
      for(int k=0;k<4;k++) if(s3.prime_pow_sum(k,v)!=R(c[k])){printf("pps n=%lld k=%lld v=%lld md=%lld got %lld exp %lld\n",n,k,v,md,s3.prime_pow_sum(k,v),R(c[k]));return 1;}
      if(s3.pi(v)!=R(c[0])){puts("pi");return 1;} cases++; }
    __int128 a=0,b=0,c=0,e=0; for(int i=1;i<=n;i++){a+=phi[i];b+=d[i];c+=sg[i];e+=mu2[i];}
    Min_25_Sieve s1(n,1,md), s0(n,0,md), s2(n,2,md);
    int r1=s1.multiplicative_sum({-1,1},[&](int p,int e,int pe)->int{return pe/p*(p-1);});
    int r2=s0.multiplicative_sum({2},[&](int p,int e,int pe)->int{return e+1;});
    int r3=s1.multiplicative_sum({1,1},[&](int p,int e,int pe)->int{return (pe*p-1)/(p-1);});
    int r4=s0.multiplicative_sum({1},[&](int p,int e,int pe)->int{return e==1;});
    int r5=s2.multiplicative_sum({-1,1},[&](int p,int e,int pe)->int{return pe/p*(p-1);});
    if(r1!=R(a)||r2!=R(b)||r3!=R(c)||r4!=R(e)||r5!=R(a)){printf("mult n=%lld md=%lld %lld %lld %lld %lld\n",n,md,r1,r2,r3,r4);return 1;}
    cases+=5;
  }
  // large: pi(1e10)=455052511, pi(1e11)=4118054813, sum primes <=1e9 = 24739512092254535
  Min_25_Sieve a(10000000000LL,0,0); if(a.pi(10000000000LL)!=455052511){puts("pi1e10");return 1;}
  Min_25_Sieve b(1000000000LL,1,0); if(b.prime_pow_sum(1,1000000000LL)!=24739512092254535LL){puts("sum1e9");return 1;}
  printf("min25 ok %lld\n",cases+2);
}
