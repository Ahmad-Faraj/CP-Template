// Example: DFS - CSES 1668 "Building Teams" (https://cses.fi/problemset/task/1668)
// Task: split pupils into two teams so no two friends share a team; print teams or IMPOSSIBLE.
// Uses: DFS D(n), add_edge(u, v, true), dfs() (bipartite?), color[]
// Verified: CSES AC https://cses.fi/problemset/result/19528855/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/DFS.cpp"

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
    DFS D(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        D.add_edge(a, b, true); // both ways, so dfs() really answers "bipartite"
    }
    if (!D.dfs()) {
        cout << "IMPOSSIBLE" << endl;
        return;
    }
    for (int i = 1; i <= n; i++) cout << D.color[i] + 1 << ' '; // colours are 0 / 1
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
