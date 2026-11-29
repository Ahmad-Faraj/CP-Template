// Example: DSU - Library Checker "Unionfind" (https://judge.yosupo.jp/problem/unionfind)
// Task: n isolated vertices; add edge (u, v), or print 1 if u and v are connected, else 0.
// Uses: DSU<int, 0> d(n); d.union_sets(u, v); d.is_same_sets(u, v).
// Verified: Library Checker unionfind official data, all 18 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/DSU.cpp"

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
    DSU<int, 0> d(n); // nodes 0..n-1
    while (q--) {
        int type, u, v;
        cin >> type >> u >> v;
        if (type == 0) d.union_sets(u, v);
        else cout << d.is_same_sets(u, v) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
