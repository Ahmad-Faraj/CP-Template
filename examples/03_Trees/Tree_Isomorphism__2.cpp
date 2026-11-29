// Example: Tree_Isomorphism - CSES 1701 "Tree Isomorphism II" (https://cses.fi/problemset/task/1701)
// Task: t tests; two unrooted trees on n nodes; are they isomorphic?
// Uses: canonical_unrooted(adj1, n) == canonical_unrooted(adj2, n).
// Verified: PENDING cses 1701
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
    cout << (canonical_unrooted(adj1, n) == canonical_unrooted(adj2, n) ? "YES" : "NO") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
