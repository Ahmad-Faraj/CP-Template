// Example: Centroid_Decomposition - Codeforces 342E "Xenia and Tree" (https://codeforces.com/problemset/problem/342/E)
// Task: node 1 starts red; paint node v red, or print the distance from v to the nearest red node.
// Uses: centroid_decomposition cd(n); cd.add_edge; cd.decompose(); walk cd.par[] up; LCA for dist.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/342/400956072
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/Centroid_Decomposition.cpp"
#include "../../03_Trees/LCA.cpp"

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
    int n, m;
    cin >> n >> m;
    centroid_decomposition cd(n);
    LCA g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        cd.add_edge(u, v);
        g.add_edge(u, v);
    }
    cd.decompose();
    g.build(1);
    // best[c] = distance from centroid c to the nearest red node in c's centroid subtree
    vector<int> best(n + 1, LLONG_MAX / 2);
    auto paint = [&](int v) {
        for (int c = v; c != -1; c = cd.par[c]) best[c] = min(best[c], g.dist(c, v));
    };
    paint(1);
    while (m--) {
        int type, v;
        cin >> type >> v;
        if (type == 1) paint(v);
        else {
            int ans = LLONG_MAX;
            for (int c = v; c != -1; c = cd.par[c]) ans = min(ans, best[c] + g.dist(c, v));
            cout << ans << endl;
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
