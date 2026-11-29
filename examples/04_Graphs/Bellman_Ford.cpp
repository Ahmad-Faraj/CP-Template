// Example: Bellman_Ford - CSES 1673 "High Score" (https://cses.fi/problemset/task/1673)
// Task: maximum score of a path 1 -> n in a directed weighted graph, -1 if it is unbounded.
// Uses: Bellman_Ford<ll> g(n), add_edge(u, v, -w), shortest_path(src), is_neg(d)
// Verified: CSES AC https://cses.fi/problemset/result/19399262/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Bellman_Ford.cpp"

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
    Bellman_Ford<ll> g(n);
    for (int i = 0; i < m; i++) {
        int a, b, x;
        cin >> a >> b >> x;
        g.add_edge(a, b, -x); // longest path = shortest path on negated weights
    }
    auto d = g.shortest_path(1);
    // NEG = a negative cycle (positive in the original) lies on some 1 -> n path
    if (Bellman_Ford<ll>::is_neg(d[n])) cout << -1 << endl;
    else cout << -d[n] << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
