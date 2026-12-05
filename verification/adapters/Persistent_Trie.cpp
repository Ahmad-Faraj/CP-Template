// Official-data adapter for data_structure/range_kth_smallest; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../01_Data_Structures/Persistent_Trie.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);int n,q;cin>>n>>q;Persistent_Trie<> t;for(int i=0;i<n;i++){ll x;cin>>x;t.push(x);}while(q--){int l,r,k;cin>>l>>r>>k;cout<<t.kth(l,r,k+1)<<'\n';}}
