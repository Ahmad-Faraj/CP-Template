// Official-data adapter for tree/frequency_table_of_tree_distance; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../03_Trees/Paths_Of_Each_Length.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n;cin>>n;Paths_Of_Each_Length g(n);for(int i=1;i<n;i++){int u,v;cin>>u>>v;g.add_edge(u+1,v+1);}auto a=g.solve();for(int i=1;i<n;i++)cout<<a[i]<<' ';cout<<'\n';}
