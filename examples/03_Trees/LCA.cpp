// Example: LCA - Library Checker "Jump on Tree" (https://judge.yosupo.jp/problem/jump_on_tree)
// Task: for each query (s, t, i) print the i-th vertex on the path s..t, or -1 if it is too short.
// Uses: LCA g(n); g.add_edge(u, v); g.build(1); g.get_lca(u, v); g.dep[u]; g.kth_ancestor(u, k).
// Verified: Library Checker jump_on_tree official data, all 21 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/LCA.cpp"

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
    int n, q;
    cin >> n >> q;
    LCA g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g.add_edge(u + 1, v + 1);
    }
    g.build(1);
    while (q--) {
        int s, t, i;
        cin >> s >> t >> i;
        s++, t++;
        int l = g.get_lca(s, t), up = g.dep[s] - g.dep[l], len = up + g.dep[t] - g.dep[l];
        if (i > len) cout << -1 << endl;
        else if (i <= up) cout << g.kth_ancestor(s, i) - 1 << endl;  // still climbing from s
        else cout << g.kth_ancestor(t, len - i) - 1 << endl;          // going down towards t
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
