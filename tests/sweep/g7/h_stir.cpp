#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Stirling_Bell.cpp"
signed main(){
  long long cases=0;
  for(int md: {1000000007LL, 998244353LL, 101LL}){
    int N = md==101? 12 : 9;
    Stirling_Bell sb(N,md); Stirling_Bell sb2(N,md,false);
    // brute via permutations / set partitions
    for(int n=0;n<=N;n++){
      // s1: count perms by cycles (n<=8 brute), else recurrence check
      if(n<=8){ vector<int> p(n); iota(p.begin(),p.end(),0); vector<int> c1(n+1,0); int der=0;
        do{ vector<int> vis(n,0); int cyc=0; for(int i=0;i<n;i++) if(!vis[i]){cyc++; for(int j=i;!vis[j];j=p[j]) vis[j]=1;} c1[cyc]++; bool fx=false; for(int i=0;i<n;i++) if(p[i]==i) fx=true; if(!fx) der++; }while(next_permutation(p.begin(),p.end()));
        for(int k=0;k<=n;k++) if(sb.s1[n][k]!=c1[k]%md){printf("s1 %lld %lld\n",n,k);return 1;}
        if(sb.derange[n]!=der%md || sb2.derange[n]!=der%md){printf("der %lld\n",n);return 1;}
        // set partitions via restricted growth strings
        vector<int> c2(n+1,0); int bell=0; vector<int> a(n,0);
        function<void(int,int)> rg=[&](int i,int mx){ if(i==n){c2[mx]++;bell++;return;} for(int v=0;v<=mx;v++){a[i]=v; rg(i+1, max(mx, v+1));} };
        rg(0,0);
        for(int k=0;k<=n;k++){ if(sb.s2[n][k]!=c2[k]%md){printf("s2 %lld %lld\n",n,k);return 1;} if(sb.stirling2_single(n,k)!=c2[k]%md){printf("s2single %lld %lld\n",n,k);return 1;} }
        if(sb.stirling2_single(n,n+1)!=0) return 1;
        if(sb.bell[n]!=bell%md || sb2.bell[n]!=bell%md){printf("bell %lld\n",n);return 1;}
        cases+=4; }
      // ncr, catalan, ballots by brute sequences
      for(int r=-1;r<=2*N+3;r++){ int e=0; if(r>=0&&r<=n){ e=1; for(int i=0;i<r;i++) e=e*(n-i)/(i+1);} if(sb.ncr(n,r)!=e%md){printf("ncr\n");return 1;} }
      { // catalan(n): count balanced strings of length 2n
        int cnt=0; for(int m=0;m<(1LL<<(2*n));m++){ int bal=0,ok=1; for(int i=0;i<2*n;i++){bal+= (m>>i&1)?1:-1; if(bal<0){ok=0;break;}} if(ok&&bal==0)cnt++; } if(sb.catalan(n)!=cnt%md){printf("cat %lld\n",n);return 1;} }
      for(int m=0;m<=N;m++){ if(n+m>16) continue; int ws=0,ww=0, tot=n+m;
        for(int msk=0;msk<(1LL<<tot);msk++){ if(__builtin_popcountll(msk)!=n) continue; int bal=0,st=1,wk=1; for(int i=0;i<tot;i++){bal+=(msk>>i&1)?1:-1; if(bal<=0) st=0; if(bal<0) wk=0;} ws+=st; ww+=wk; }
        if(tot==0) ws=1;
        if(sb.ballot_strict(n,m)!=ws%md){printf("bstrict %lld %lld got %lld exp %lld\n",n,m,sb.ballot_strict(n,m),ws);return 1;}
        if(sb.ballot_weak(n,m)!=ww%md){printf("bweak %lld %lld\n",n,m);return 1;} cases+=2; }
    }
  }
  // big: stirling2_single huge n vs table at N=60 recurrence for n<=60 already; check S2(1e18,2)=2^(1e18-1)-1
  Stirling_Bell big(3000); int n=1000000000000000000LL; if(big.stirling2_single(n,2)!=(big.power(2,n-1)-1+big.mod)%big.mod){puts("big s2");return 1;}
  for(int k=0;k<=3000;k+=250) if(big.stirling2_single(3000,k)!=big.s2[3000][k]){puts("s2 table vs single");return 1;}
  printf("stir ok %lld\n",cases);
}
