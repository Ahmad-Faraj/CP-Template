// Example: MO_On_Tree - SPOJ COT2 "Count on a tree II" (https://www.spoj.com/problems/COT2/)
// Task: tree with a weight per node; each query "u v": number of distinct weights on the path u..v.
// Uses: MoTree<int> mo(n, m, G, V) (default add/remove count distinct), mo.add_query(u, v),
//       mo.run().
// Verified: SPOJ AC https://www.spoj.com/status/ns=36096086
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/MO_On_Tree.cpp"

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
    int n, m;
    cin >> n >> m;
    vector<int> w(n + 1), s;
    for (int i = 1; i <= n; i++) cin >> w[i], s.push_back(w[i]);
    sort(all(s));
    s.erase(unique(all(s)), s.end());
    vector<int> V(n + 1, 0); // compressed weights: freq[] is indexed by value
    for (int i = 1; i <= n; i++) V[i] = lower_bound(all(s), w[i]) - s.begin();
    vector<vector<pair<int, int>>> G(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back({v, 0});
        G[v].push_back({u, 0});
    }
    MoTree<int> mo(n, m, G, V);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        mo.add_query(u, v);
    }
    for (auto &it : mo.run()) cout << it << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
