// Example: Li_Chao_Tree - Library Checker "Segment Add Get Min" (https://judge.yosupo.jp/problem/segment_add_get_min)
// Task: segments y = a x + b on [l, r); add more, and ask the minimum y at x = p (or INFINITY).
// Uses: LiChaoTree t(-1e9, 1e9); t.add_segment({a, b}, l, r - 1); t.query(p) (INF = no line).
// Verified: Library Checker segment_add_get_min official data, all 13 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Li_Chao_Tree.cpp"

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
    LiChaoTree t(-1e9, 1e9);
    for (int i = 0; i < n; i++) {
        int l, r, a, b;
        cin >> l >> r >> a >> b;
        t.add_segment({a, b}, l, r - 1); // [l, r) -> inclusive [l, r - 1]
    }
    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int l, r, a, b;
            cin >> l >> r >> a >> b;
            t.add_segment({a, b}, l, r - 1);
        } else {
            int p;
            cin >> p;
            int res = t.query(p);
            if (res >= LiChaoTree::INF) cout << "INFINITY" << endl;
            else cout << res << endl;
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
