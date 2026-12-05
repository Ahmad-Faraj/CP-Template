// Example: Min_Cost_Max_Flow - CSES 2121 "Parcel Delivery" (https://cses.fi/problemset/task/2121)
// Task: send k parcels 1 -> n; route i carries at most r parcels at c each. Min cost, or -1.
// Uses: MCMF F(n), add_edge(u, v, cap, cost), solve(s, t, goal)
// Verified: CSES AC https://cses.fi/problemset/result/19526394/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Min_Cost_Max_Flow.cpp"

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
    int n, m, k;
    cin >> n >> m >> k;
    MCMF F(n);
    for (int i = 0; i < m; i++) {
        int a, b, r, c;
        cin >> a >> b >> r >> c;
        F.add_edge(a, b, r, c);
    }
    auto [flow, cost] = F.solve(1, n, k); // goal = k caps the flow
    cout << (flow < k ? -1 : cost) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
