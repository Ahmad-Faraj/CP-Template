// Official distinct-substring adapter; comparisons also have byte-order regression tests.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../06_Strings/Suffix_Array_Queries.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);string s;cin>>s;Suffix_Array_Queries a(s);cout<<a.distinct()<<'\n';}
