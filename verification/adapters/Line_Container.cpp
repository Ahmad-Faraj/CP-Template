// Official-data adapter for data_structure/line_add_get_min; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../05_DP/Line_Container.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n,q;cin>>n>>q;Line_Container h(false);while(n--){ll a,b;cin>>a>>b;h.add(a,b);}while(q--){int t;cin>>t;if(t==0){ll a,b;cin>>a>>b;h.add(a,b);}else{ll x;cin>>x;cout<<h.query(x)<<'\n';}}}
