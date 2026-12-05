// Example: Hopcroft_Karp - Library Checker "Matching on Bipartite Graph" (https://judge.yosupo.jp/problem/bipartitematching)
// Task: maximum matching between L left and R right vertices; print its size and its edges.
// Uses: HopcroftKarp M(L, R), add_edge(u, v), maximum_matching(), pairs()
// Verified: CSES AC https://cses.fi/problemset/result/19524869/ (School Dance adapter, 1-based input/output)
// Also: iterative version passes all 44 official Library Checker cases locally within 5s each.
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Hopcroft_Karp.cpp"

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
    int L, R, m;
    cin >> L >> R >> m;
    HopcroftKarp M(L, R);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        M.add_edge(a + 1, b + 1); // both sides are 1-based
    }
    cout << M.maximum_matching() << endl;
    for (auto &[u, v] : M.pairs()) cout << u - 1 << ' ' << v - 1 << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
