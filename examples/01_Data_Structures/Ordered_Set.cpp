// Example: Ordered_Set - Library Checker "Ordered Set" (https://judge.yosupo.jp/problem/ordered_set)
// Task: a set with insert, erase, x-th smallest, count <= x, predecessor and successor of x.
// Uses: ordered_set<int> s; s.insert / erase / find_by_order / order_of_key / lower_bound / size.
// Verified: Library Checker ordered_set official data, all 37 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Ordered_Set.cpp"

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
    ordered_set<int> s;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        s.insert(x);
    }
    while (q--) {
        int type, x;
        cin >> type >> x;
        if (type == 0) s.insert(x);
        else if (type == 1) s.erase(x);
        else if (type == 2) cout << ((int)s.size() < x ? -1 : *s.find_by_order(x - 1)) << endl;
        else if (type == 3) cout << s.order_of_key(x + 1) << endl; // elements <= x
        else if (type == 4) {
            int k = s.order_of_key(x + 1);
            cout << (k == 0 ? -1 : *s.find_by_order(k - 1)) << endl;
        } else {
            auto it = s.lower_bound(x);
            cout << (it == s.end() ? -1 : *it) << endl;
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
