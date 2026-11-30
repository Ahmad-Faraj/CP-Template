#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Q_Binomial.cpp"
int pw(int b,int e,int m){int r=1%m;b=((b%m)+m)%m;while(e){if(e&1)r=r*b%m;b=b*b%m;e>>=1;}return r;}
int rankq(vector<vector<int>> M,int q){ int r=0,R=M.size(),C=R?M[0].size():0; for(int c=0;c<C&&r<R;c++){int p=-1;for(int i=r;i<R;i++) if(M[i][c]){p=i;break;} if(p<0)continue; swap(M[p],M[r]); int iv=pw(M[r][c],q-2,q); for(int j=0;j<C;j++) M[r][j]=M[r][j]*iv%q; for(int i=0;i<R;i++) if(i!=r&&M[i][c]){int f=M[i][c]; for(int j=0;j<C;j++) M[i][j]=((M[i][j]-f*M[r][j])%q+q)%q;} r++;} return r;}
signed main(){
  long long cases=0;
  vector<pair<int,int>> cfg; // (mod, q)
  for(int mod: {1000000007LL, 998244353LL, 13LL, 7LL, 2LL, 3LL}) for(int q: {-3LL,-1LL,0LL,1LL,2LL,3LL,5LL,1000000007LL+2, 13LL}) cfg.push_back({mod,q});
  for(auto [mod,q]:cfg){
    int qm=((q%mod)+mod)%mod; int ordq=0; if(qm!=1 && qm!=0){ int x=qm; for(int i=1;i<=200;i++){ if(x==1){ordq=i;break;} x=x*qm%mod;} }
    int N=30; if(qm==1) N=min(N,mod-1); if(ordq) N=min(N,ordq-1);
    Q_Binomial qb(N,q,mod);
    vector<vector<int>> G(N+1,vector<int>(N+1,0));
    for(int n=0;n<=N;n++){G[n][0]=1%mod; for(int r=1;r<=n;r++) G[n][r]=(G[n-1][r-1]+pw(qm,r,mod)*(r<=n-1?G[n-1][r]:0))%mod;}
    for(int n=-1;n<=N;n++) for(int r=-2;r<=N+1;r++){
      int e = (n<0||r<0||r>n)?0:G[n][r]; if(qb.binom(n,r)!=e){printf("binom mod=%lld q=%lld n=%lld r=%lld got %lld exp %lld\n",mod,q,n,r,qb.binom(n,r),e);return 1;}
      if(n>=0&&r>=0&&r<=n){ // perm = binom * [r]!
        int f=1%mod; int qi=0; for(int i=1;i<=r;i++){ qi=0; for(int t=0;t<i;t++) qi=(qi+pw(qm,t,mod))%mod; f=f*qi%mod;} if(qb.perm(n,r)!=e*f%mod){puts("perm");return 1;}
        int ind=1%mod; for(int i=0;i<r;i++) ind=ind*((pw(qm,n,mod)-pw(qm,i,mod)+mod)%mod)%mod; if(qb.independent(n,r)!=ind){printf("indep mod=%lld q=%lld n=%lld k=%lld got %lld exp %lld\n",mod,q,n,r,qb.independent(n,r),ind);return 1;}
      } else if(qb.perm(n,r)!=0||qb.independent(n,r)!=0){puts("oob");return 1;}
      cases++;
    }
  }
  // rank_count brute over GF(2) and GF(3): n x k matrices
  for(int q: {2LL,3LL}) for(int n=0;n<=4;n++) for(int k=0;k<=3;k++){ if(pow(q,n*k)>600000) continue; Q_Binomial qb(8,q,1000000007);
    vector<int> cnt(6,0); int tot=1; for(int i=0;i<n*k;i++) tot*=q;
    for(int msk=0;msk<tot;msk++){ vector<vector<int>> M(n,vector<int>(k)); int x=msk; for(int i=0;i<n;i++) for(int j=0;j<k;j++){M[i][j]=x%q;x/=q;} cnt[rankq(M,q)]++; }
    for(int r=-1;r<=5;r++){ int e=(r<0||r>5)?0:cnt[r]; if(qb.rank_count(n,k,r)!=e){printf("rank q=%lld n=%lld k=%lld r=%lld got %lld exp %lld\n",q,n,k,r,qb.rank_count(n,k,r),e);return 1;} cases++; } }
  Q_Binomial z(0,2,1000000007); if(z.binom(0,0)!=1) return 1;
  printf("qbin ok %lld\n",cases);
}
