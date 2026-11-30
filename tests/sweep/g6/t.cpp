#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "07_Math/Berlekamp_Massey.cpp"
signed main(){ Berlekamp_Massey bm; printf("%lld %lld\n", bm.kth_with({-1},{-1},3), bm.kth_with({1,1},{-1,2},5)); }
