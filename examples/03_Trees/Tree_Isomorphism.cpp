// Example: Tree_Isomorphism - CSES 1700 "Tree Isomorphism I" (https://cses.fi/problemset/task/1700)
// Task: t tests; two trees on n nodes, both rooted at 1; are they isomorphic as rooted trees?
// Uses: canonical_rooted(adj1, 1) == canonical_rooted(adj2, 1).
// Verified: PENDING cses 1700
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/Tree_Isomorphism.cpp"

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
    vector<vector<int>> adj1(n + 1), adj2(n + 1);
    for (auto *adj : {&adj1, &adj2})
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            (*adj)[u].push_back(v);
            (*adj)[v].push_back(u);
        }
    cout << (canonical_rooted(adj1, 1) == canonical_rooted(adj2, 1) ? "YES" : "NO") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
