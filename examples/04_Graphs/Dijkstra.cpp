// Example: Dijkstra - Library Checker "Shortest Path" (https://judge.yosupo.jp/problem/shortest_path)
// Task: shortest s -> t path in a directed graph with non-negative weights; print it or -1.
// Uses: Dijkstra<ll> g(n), add_edge(u, v, w, false), shortest_path(s, t), path(s, t), INF
// Verified: Library Checker shortest_path official data, all 29 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Dijkstra.cpp"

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
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    Dijkstra<ll> g(n); // nodes 0..n-1 fit in the 1-based 0..n arrays
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        g.add_edge(a, b, c, false); // directed: add_edge is undirected by default
    }
    int d = g.shortest_path(s, t);
    if (d == Dijkstra<ll>::INF) {
        cout << -1 << endl;
        return;
    }
    auto p = g.path(s, t);
    cout << d << ' ' << p.size() - 1 << endl;
    for (int i = 0; i + 1 < (int)p.size(); i++) cout << p[i] << ' ' << p[i + 1] << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
