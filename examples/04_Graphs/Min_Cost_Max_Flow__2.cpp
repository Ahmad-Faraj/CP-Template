// Example: Min_Cost_Max_Flow - CSES 2129 "Task Assignment" (https://cses.fi/problemset/task/2129)
// Task: n employees, n tasks, cost matrix; give each employee one task at least total cost.
// Uses: MCMF F(2n + 2), add_edge(u, v, cap, cost, id), solve(s, t), flow_through[id]
// Verified: PENDING cses 2129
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
    int n;
    cin >> n;
    // employees 1..n, tasks n+1..2n, source 0, sink 2n+1; edge id i*n+j = employee i -> task j
    int s = 0, t = 2 * n + 1;
    MCMF F(t);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int c;
            cin >> c;
            F.add_edge(i + 1, n + 1 + j, 1, c, i * n + j);
        }
    for (int i = 1; i <= n; i++) F.add_edge(s, i, 1, 0), F.add_edge(n + i, t, 1, 0);
    auto [flow, cost] = F.solve(s, t);
    cout << cost << endl;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (F.flow_through[i * n + j]) cout << i + 1 << ' ' << j + 1 << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
