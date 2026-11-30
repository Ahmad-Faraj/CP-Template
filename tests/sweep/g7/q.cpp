#include <bits/stdc++.h>
int main(){long long n=1000000000000LL; int L=1000000; std::vector<int> mu(L+1,1),isc(L+1,0); for(int i=2;i<=L;i++) if(!isc[i]){for(int j=i;j<=L;j+=i){isc[j]=j>i?1:isc[j]; mu[j]=-mu[j];} for(long long j=1LL*i*i;j<=L;j+=1LL*i*i) mu[j]=0;} long long s=0; for(long long d=1;d<=L;d++) s+=mu[d]*(n/(d*d)); printf("%lld\n",s);}
