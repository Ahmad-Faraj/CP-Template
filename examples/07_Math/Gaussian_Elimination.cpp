// Example: Gaussian_Elimination - Codeforces 113D "Museum" (https://codeforces.com/problemset/problem/113/D)
// Task: two walkers move randomly in a graph; probability they first meet in each room.
// Uses: Gauss g(aug, N, N); g.answer (expected visits of every pair state).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/113/399193463
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Gaussian_Elimination.cpp"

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
    int n, m, a, b;
    cin >> n >> m >> a >> b;
    a--, b--;
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v), adj[v].push_back(u);
    }
    vector<double> p(n);
    for (auto &it : p) cin >> it;
    // T[u][w] = probability of moving from room u to room w in one minute
    vector<vector<double>> T(n, vector<double>(n, 0));
    for (int u = 0; u < n; u++) {
        T[u][u] = p[u];
        for (auto w : adj[u]) T[u][w] += (1 - p[u]) / adj[u].size();
    }
    // E[i][j] = expected number of minutes the pair spends in (i, j); (i, i) is absorbing
    int N = n * n;
    vector<vector<double>> aug(N, vector<double>(N + 1, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int r = i * n + j;
            aug[r][r] += 1;
            if (i == a && j == b) aug[r][N] = 1;
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    if (u != v) aug[r][u * n + v] -= T[u][i] * T[v][j];
        }
    Gauss g(aug, N, N);
    cout << fixed << setprecision(10);
    for (int k = 0; k < n; k++) cout << g.answer[k * n + k] << (k + 1 < n ? ' ' : '\n');
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
