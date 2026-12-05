// Example: Small_To_Large - CSES 1139 "Distinct Colors" (https://cses.fi/problemset/task/1139)
// Task: tree rooted at 1, a colour on every node; the number of distinct colours in every subtree.
// Uses: Small_To_Large S(n); S.add_edge(u, v); S.colors[u].insert(c); S.run(1).
// Verified: CSES AC https://cses.fi/problemset/result/19526411/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/Small_To_Large.cpp"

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
    Small_To_Large S(n);
    for (int i = 1; i <= n; i++) {
        int c;
        cin >> c;
        S.colors[i].insert(c); // a set, so colours up to 1e9 need no compression
    }
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        S.add_edge(u, v);
    }
    vector<int> ans = S.run(1);
    for (int i = 1; i <= n; i++) cout << ans[i] << " \n"[i == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
