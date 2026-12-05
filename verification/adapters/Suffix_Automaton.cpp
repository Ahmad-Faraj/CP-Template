// Official-data adapter for string/number_of_substrings; scope: the operations used below.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../06_Strings/Suffix_Automaton.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);string s;cin>>s;Suffix_Automaton<> a(s);cout<<a.distinct_substrings()<<'\n';}
