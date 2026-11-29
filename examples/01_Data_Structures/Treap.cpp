// Example: Treap - Library Checker "Ordered Set" (https://judge.yosupo.jp/problem/ordered_set)
// Task: a set with insert, erase, x-th smallest, count <= x, predecessor and successor of x.
// Uses: Treap<int> t; t.insert / erase / count / kth / lower_bound / upper_bound / size.
// Verified: Library Checker ordered_set official data, all 37 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Treap.cpp"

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
    Treap<int> t;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        t.insert(x);
    }
    while (q--) {
        int type, x;
        cin >> type >> x;
        if (type == 0) {
            if (!t.count(x)) t.insert(x); // a set: keep one copy
        } else if (type == 1) t.erase(x);
        else if (type == 2) cout << (t.size() < x ? -1 : t.kth(x - 1)) << endl;
        else if (type == 3) cout << t.upper_bound(x) << endl; // elements <= x
        else if (type == 4) {
            int k = t.upper_bound(x);
            cout << (k == 0 ? -1 : t.kth(k - 1)) << endl;
        } else {
            int k = t.lower_bound(x); // elements < x, so kth(k) is the first >= x
            cout << (k == t.size() ? -1 : t.kth(k)) << endl;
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
