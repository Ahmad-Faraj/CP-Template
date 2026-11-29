// Example: Cartesian_Tree - Library Checker "Cartesian Tree" (https://judge.yosupo.jp/problem/cartesian_tree)
// Task: build the min-rooted Cartesian tree of distinct a[0..n-1]; print each node's parent.
// Uses: Cartesian_Tree<int> ct(a, false); ct.parent[i]; ct.root.
// Verified: Library Checker cartesian_tree official data, all 25 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Cartesian_Tree.cpp"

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
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    Cartesian_Tree<int> ct(a, false); // min-heap: the smallest element is the root
    for (int i = 1; i <= n; i++) {
        int p = i == ct.root ? i : ct.parent[i]; // the root is its own parent here
        cout << p - 1 << " \n"[i == n];
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
