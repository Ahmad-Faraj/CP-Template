// CSES 1651 Range Update Queries: range add and point query.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../02_Range_Query/Segment_Tree_Lazy.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int n,q;cin>>n>>q;vector<long long>a(n);for(auto&x:a)cin>>x;
 Lazy_Segment_Tree t;t.init(n);t.build(a);
 while(q--){int type;cin>>type;if(type==1){int l,r,x;cin>>l>>r>>x;t.update(l,r,x);}else{int k;cin>>k;cout<<t.query(k,k)<<'\n';}}
}
