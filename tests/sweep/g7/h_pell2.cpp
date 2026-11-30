#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../07_Math/Pell.cpp"
signed main(){ for(int n: {9223372036854775807LL, 9223372030926249001LL, 9223372030926249000LL}){int r=Pell::isq(n); if(!((__int128)r*r<=n && (__int128)(r+1)*(r+1)>n)) puts("isq bad");} for(int D: {9000000000000000000LL, 9223372036854775807LL, 9223372030926249001LL-1}){auto [o,x,y]=Pell::fundamental(D); printf("%lld %d %s\n",D,(int)o,Pell::to_string(x).c_str());} }
