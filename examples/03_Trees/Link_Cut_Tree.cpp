// Example: Link_Cut_Tree - Library Checker "Dynamic Tree Vertex Add Path Sum" (https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum)
// Task: a tree that changes (delete edge u-v, add edge w-x), point add, and path sum u..v.
// Uses: LCT t(n); t.upd(u, x); t.link(u, v); t.make_root(u) + t.cut(v); t.query(u, v).
// Verified: Library Checker dynamic_tree_vertex_add_path_sum official data, all 15 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/Link_Cut_Tree.cpp"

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
    LCT t(n);
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        t.upd(i, x);
    }
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        t.link(u + 1, v + 1);
    }
    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int u, v, w, x;
            cin >> u >> v >> w >> x;
            t.make_root(u + 1); // now u is v's parent, so cut(v) removes edge u-v
            t.cut(v + 1);
            t.link(w + 1, x + 1);
        } else if (type == 1) {
            int p, x;
            cin >> p >> x;
            t.upd(p + 1, x);
        } else {
            int u, v;
            cin >> u >> v;
            cout << t.query(u + 1, v + 1) << endl;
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
