// Official-data adapter for polynomial/inv_of_formal_power_series; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../07_Math/Poly_Ops.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;cin>>n;vector<ll>a(n);for(auto&x:a)cin>>x;auto b=Poly_Ops::inverse(a,n);for(ll x:b)cout<<x<<' ';cout<<'\n';}
