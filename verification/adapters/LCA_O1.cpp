// Official-data adapter for tree/lca; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../03_Trees/LCA_O1.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n,q;cin>>n>>q;LCA_O1 g(n);for(int v=1;v<n;v++){int p;cin>>p;g.add_edge(p+1,v+1);}g.build();while(q--){int u,v;cin>>u>>v;cout<<g.lca(u+1,v+1)-1<<'\n';}}
