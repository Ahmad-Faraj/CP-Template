// Example: SCC_Tarjan - Library Checker "Strongly Connected Components" (https://judge.yosupo.jp/problem/scc)
// Task: print the SCCs of a digraph in topological order (an edge never points backwards).
// Uses: Strongly_Connected_Components g(n), add_edge(u, v), run(), component_count(), components
// Verified: Library Checker scc official data, all 12 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/SCC_Tarjan.cpp"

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
    Strongly_Connected_Components g(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g.add_edge(a + 1, b + 1);
    }
    g.run();
    cout << g.component_count() << endl;
    // Tarjan finishes components in reverse topological order, so print them backwards
    for (int c = g.component_count() - 1; c >= 0; c--) {
        cout << g.components[c].size();
        for (auto &v : g.components[c]) cout << ' ' << v - 1;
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
