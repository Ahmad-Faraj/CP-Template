// Example: Euler_Tour - Library Checker "Vertex Add Subtree Sum" (https://judge.yosupo.jp/problem/vertex_add_subtree_sum)
// Task: rooted tree with values; add x to a[u], or print the sum of a over the subtree of u.
// Uses: Euler_Tour E(n); E.add_edge; E.build(1); E.flatten(a); E.start[u], E.finish[u] + Fenwick.
// Verified: Library Checker vertex_add_subtree_sum official data, all 16 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Fenwick_Tree.cpp"
#include "../../03_Trees/Euler_Tour.cpp"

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
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    Euler_Tour E(n);
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        E.add_edge(p + 1, i);
    }
    E.build(1);
    vector<int> flat = E.flatten(a); // flat[start[u]] = a[u], index 0 unused
    FenwickTree<> ft(vector<int>(flat.begin() + 1, flat.end()));
    while (q--) {
        int type, u;
        cin >> type >> u;
        u++;
        if (type == 0) {
            int x;
            cin >> x;
            ft.add(E.start[u], x);
        } else {
            cout << ft.sum(E.start[u], E.finish[u]) << endl;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
