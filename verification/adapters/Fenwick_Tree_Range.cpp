// Official-data adapter for data_structure/point_add_range_sum; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../02_Range_Query/Fenwick_Tree_Range.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n,q;cin>>n>>q;vector<ll>a(n);for(auto&x:a)cin>>x;Fenwick_Tree_Range t(a);while(q--){int typ;cin>>typ;if(typ==0){int p;ll x;cin>>p>>x;t.add(p+1,x);}else{int l,r;cin>>l>>r;cout<<t.sum(l+1,r)<<'\n';}}}
