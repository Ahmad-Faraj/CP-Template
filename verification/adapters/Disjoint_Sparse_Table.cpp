// Official-data adapter for data_structure/staticrmq; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../01_Data_Structures/Disjoint_Sparse_Table.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n,q;cin>>n>>q;vector<ll>a(n);for(auto&x:a)cin>>x;Disjoint_Sparse_Table<ll> st(a,[](ll x,ll y){return min(x,y);});while(q--){int l,r;cin>>l>>r;cout<<st.query(l,r-1)<<'\n';}}
