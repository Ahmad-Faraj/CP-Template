// Example: Bipartite_Check - Codeforces 687A "NP-Hard Problem" (https://codeforces.com/problemset/problem/687/A)
// Task: split the vertices into two disjoint vertex covers, or print -1.
// Uses: Bipartite_Check B(n), add_edge(u, v), run() (empty = odd cycle)
// Verified: Codeforces AC https://codeforces.com/problemset/submission/687/399162042
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Bipartite_Check.cpp"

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
    Bipartite_Check B(n);
    vector<int> deg(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        B.add_edge(u, v);
        deg[u]++, deg[v]++;
    }
    auto c = B.run();
    if (c.empty()) {
        cout << -1 << endl;
        return;
    }
    // the two colour classes are the two covers; isolated vertices go in neither
    for (int side = 1; side <= 2; side++) {
        vector<int> s;
        for (int i = 1; i <= n; i++)
            if (deg[i] && c[i] == side) s.push_back(i);
        cout << s.size() << endl;
        for (auto &it : s) cout << it << ' ';
        cout << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
