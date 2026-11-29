// Example: Palindromic_Tree - Library Checker "Eertree" (https://judge.yosupo.jp/problem/eertree)
// Task: eertree of s: parent + suffix link of each node, longest palindromic suffix per prefix.
// Uses: PalindromicTree pt(n, 26, 'a'); addChar(c, i); last; tree[v].next, .link; distinctCount().
// Verified: Library Checker eertree official data, all 24 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Palindromic_Tree.cpp"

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
    string s;
    cin >> s;
    int n = s.size();
    PalindromicTree pt(n, 26, 'a');
    vector<int> lastAt(n);
    for (int i = 0; i < n; i++) {
        pt.addChar(s[i], i + 1);
        lastAt[i] = pt.last;
    }
    // template ids: 0 = ODD, 1 = EVEN, then creation order = the problem's numbering, so id - 1
    int k = pt.tree.size();
    vector<int> par(k, 0);
    for (int u = 0; u < k; u++)
        for (auto &it : pt.tree[u].next)
            if (it) par[it] = u;
    cout << pt.distinctCount() << endl;
    for (int v = 2; v < k; v++) cout << par[v] - 1 << ' ' << pt.tree[v].link - 1 << endl;
    for (int i = 0; i < n; i++) cout << lastAt[i] - 1 << " \n"[i == n - 1];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
