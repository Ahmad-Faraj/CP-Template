// Example: Max_Flow_Dinic - CSES 1711 "Distinct Routes" (https://cses.fi/problemset/task/1711)
// Task: most days a game can be played 1 -> n, each teleporter used at most once; print routes.
// Uses: Dinic F(n), add_edge(u, v, 1), max_flow(s, t), get_paths()
// Verified: CSES AC https://cses.fi/problemset/result/19526386/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Max_Flow_Dinic.cpp"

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
    Dinic F(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        F.add_edge(a, b, 1); // unit capacity = each teleporter once
    }
    cout << F.max_flow(1, n) << endl;
    for (auto &w : F.get_paths()) {
        // get_paths gives walks that may revisit a room: cut such loops out
        vector<int> p, pos(n + 1, -1);
        for (auto &v : w) {
            if (pos[v] != -1) {
                while (p.back() != v) pos[p.back()] = -1, p.pop_back();
                continue;
            }
            pos[v] = p.size();
            p.push_back(v);
        }
        cout << p.size() << endl;
        for (auto &v : p) cout << v << ' ';
        cout << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
