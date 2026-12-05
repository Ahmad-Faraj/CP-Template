// Example: DSU_On_Tree - CSES 1139 "Distinct Colors" (https://cses.fi/problemset/task/1139)
// Task: tree rooted at 1, a colour on every node; the number of distinct colours in every subtree.
// Uses: DSU_On_Tree D(n); D.add_edge(u, v); D.col[u] = compressed colour; D.run(1).
// Verified: CSES AC https://cses.fi/problemset/result/19526416/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/DSU_On_Tree.cpp"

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
    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) cin >> c[i];
    vector<int> vals(c.begin() + 1, c.end());
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    DSU_On_Tree D(n);
    for (int i = 1; i <= n; i++) // colours go up to 1e9: compress, cnt is sized by max colour
        D.col[i] = lower_bound(all(vals), c[i]) - vals.begin();
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        D.add_edge(u, v);
    }
    vector<int> ans = D.run(1);
    for (int i = 1; i <= n; i++) cout << ans[i] << " \n"[i == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
