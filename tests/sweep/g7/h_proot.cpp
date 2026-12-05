#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Primitive_Root.cpp"
int pw(int b,int e,int m){int r=1%m;b%=m;while(e){if(e&1)r=(__int128)r*b%m;b=(__int128)b*b%m;e>>=1;}return r;}
signed main(){
  long long cases=0;
  for(int m=1;m<=700;m++){
    vector<int> ord(m,-1); int ph=0;
    for(int a=0;a<m;a++){ if(__gcd(a,m)!=1 && m>1) continue; int x=a%m,k=1; if(m==1){ord[a]=1;continue;} while(x!=1%m){x=x*a%m;k++;} ord[a]=k; }
    for(int a=0;a<m;a++) if(m==1||__gcd(a,m)==1) ph++;
    int g0=-1; for(int a=0;a<m;a++) if(ord[a]==ph && (m==1||__gcd(a,m)==1)){g0=a;break;}
    if(m==1) g0=0;
    if(primitive_root(m)!=g0){printf("proot m=%lld got %lld exp %lld\n",m,primitive_root(m),g0);return 1;}
    for(int a=-m;a<2*m;a++){ int am=((a%m)+m)%m; if(multiplicative_order(a,m)!=ord[am]){printf("ord a=%lld m=%lld got %lld exp %lld\n",a,m,multiplicative_order(a,m),ord[am]);return 1;}
      bool ip = ord[am]==ph && ord[am]!=-1; if(m==1) ip = (am==0); if(is_primitive_root(a,m)!=ip){printf("isproot a=%lld m=%lld\n",a,m);return 1;} cases+=2;}
    cases++;
  }
  vector<int> ps={2,3,5,7,11,13,17,19,23,29,31,97,101,103,257,401,409};
  for(int p:ps) for(int k=0;k<=2*p+3;k++) for(int a=-1;a<=p;a++){
    vector<int> ex; int am=((a%p)+p)%p; for(int x=0;x<p;x++){int v = (k==0)? 1%p : pw(x,k,p); if(v==am) ex.push_back(x);}
    auto got=kth_roots(k,a,p); if(got!=ex){printf("kth k=%lld a=%lld p=%lld got %zu exp %zu\n",k,a,p,got.size(),ex.size());return 1;} cases++;}
  // big
  int P=999999999989LL; auto r=kth_roots(6,64,P); for(int x:r) if(pw(x%P,1,P), (int)((__int128)1*0)) {}
  for(int x:r){__int128 v=1; for(int i=0;i<6;i++) v=v*x%P; if(v!=64){puts("bigkth");return 1;}} printf("big roots=%zu\n",r.size());
  int g=primitive_root(P); if(!is_primitive_root(g,P)||multiplicative_order(g,P)!=P-1){puts("bigproot");return 1;}
  printf("998244353 root=%lld\n",primitive_root(998244353));
  printf("proot ok %lld\n",cases);
}
