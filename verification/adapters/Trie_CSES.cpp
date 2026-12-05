// CSES 1731: trie insertion and word-end traversal. Erasure/prefix counting have local tests.
#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../06_Strings/Trie.cpp"
signed main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 string s;int k;cin>>s>>k;Trie<> t;while(k--){string w;cin>>w;t.insert(w);}
 vector<long long> dp(s.size()+1);dp[0]=1;
 for(int i=0;i<(int)s.size();i++){auto p=t.root;for(int j=i;j<(int)s.size();j++){
 p=p->child[s[j]-'a'];if(!p)break;if(p->words)dp[j+1]=(dp[j+1]+dp[i])%1000000007;}}
 cout<<dp.back()<<'\n';}
