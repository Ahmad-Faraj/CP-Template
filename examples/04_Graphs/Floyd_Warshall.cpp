// Example: Floyd_Warshall - Codeforces 25C "Roads in Berland" (https://codeforces.com/problemset/problem/25/C)
// Task: given all-pairs distances, add k roads one by one; after each print the sum over pairs.
// Uses: Floyd<ll> f(n), add_edge(u, v, w), build(), add_edge_after_build(u, v, w, true), get(u, v)
// Verified: Codeforces AC https://codeforces.com/problemset/submission/25/399160215
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Floyd_Warshall.cpp"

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
    Floyd<ll> f(n);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            int w;
            cin >> w;
            if (i != j) f.add_edge(i, j, w);
        }
    f.build();
    int k;
    cin >> k;
    while (k--) {
        int a, b, c;
        cin >> a >> b >> c;
        f.add_edge_after_build(a, b, c, true); // O(n^2) update instead of a new build()
        int s = 0;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) s += f.get(i, j);
        cout << s << ' ';
    }
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
