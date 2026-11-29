// Example: Segment_Tree_Lazy_Persistent - CSES 1737 "Range Queries and Copies" (https://cses.fi/problemset/task/1737)
// Task: lists of arrays; "1 k a x" sets a in list k to x, "2 k a b" sums [a, b] of list k,
//       "3 k" appends a copy of list k.
// Uses: PersistentSegTree<int> t(n, a), t.update(ver, l, r, v), t.query(ver, l, r), t.roots.
// Verified: CSES AC https://cses.fi/problemset/result/19399378/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Lazy_Persistent.cpp"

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
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    PersistentSegTree<int> t(n, a); // roots[k] = list k + 1
    while (q--) {
        int type, k;
        cin >> type >> k;
        k--;
        if (type == 1) {
            int p, x;
            cin >> p >> x;
            // assign = add the difference; the new version replaces list k in place
            t.update(k, p, p, x - t.query(k, p, p));
            t.roots[k] = t.roots.back();
            t.roots.pop_back();
        } else if (type == 2) {
            int l, r;
            cin >> l >> r;
            cout << t.query(k, l, r) << endl;
        } else
            t.roots.push_back(t.roots[k]);
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
