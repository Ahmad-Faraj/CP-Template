// Example: Aho_Corasick_Automaton - Library Checker "Aho-Corasick" (https://judge.yosupo.jp/problem/aho_corasick)
// Task: print the trie of the strings (parent and suffix link of every node) and each end node.
// Uses: AhoCorasickAutomaton ac; insert(s, i); build(); size(), nxt, link, node_of (insert order).
// Verified: Library Checker aho_corasick official data, all 72 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Aho_Corasick_Automaton.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

void solve() {
    int n;
    cin >> n;
    AhoCorasickAutomaton ac;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        ac.insert(s, i);
    }
    int k = ac.size();
    vector<int> par(k, 0); // read the trie edges before build() fills in the missing ones
    for (int u = 0; u < k; u++)
        for (auto &it : ac.nxt[u])
            if (it != -1) par[it] = u;
    ac.build();
    cout << k << endl;
    for (int v = 1; v < k; v++) cout << par[v] << ' ' << ac.link[v] << endl;
    for (int i = 0; i < n; i++) cout << ac.node_of[i] << " \n"[i == n - 1];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
