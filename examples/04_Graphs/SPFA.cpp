// Example: SPFA - CSES 1197 "Cycle Finding" (https://cses.fi/problemset/task/1197)
// Task: print any negative cycle of a directed graph, or NO.
// Uses: SPFA<ll> g(n + 1), add_edge(u, v, w), shortest_path(src), neg_cycle, par[]
// Verified: CSES AC https://cses.fi/problemset/result/19399233/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/SPFA.cpp"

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
    SPFA<ll> g(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        g.add_edge(a, b, c);
    }
    // super source n + 1 reaches every node, so any negative cycle is found
    for (int i = 1; i <= n; i++) g.add_edge(n + 1, i, 0);
    g.shortest_path(n + 1);
    if (!g.neg_cycle) {
        cout << "NO" << endl;
        return;
    }
    // after an early stop, any cycle in par[] is negative: walk parents until one repeats
    vector<int> state(n + 2); // 0 new, 1 on current walk, 2 done
    for (int s = 1; s <= n + 1; s++) {
        if (state[s]) continue;
        vector<int> walk;
        int u = s;
        while (u != -1 && state[u] == 0) state[u] = 1, walk.push_back(u), u = g.par[u];
        if (u != -1 && state[u] == 1) {
            vector<int> cyc{u};
            for (int v = g.par[u]; v != u; v = g.par[v]) cyc.push_back(v);
            cyc.push_back(u);
            reverse(all(cyc));
            cout << "YES" << endl;
            for (auto &it : cyc) cout << it << ' ';
            cout << endl;
            return;
        }
        for (auto &it : walk) state[it] = 2;
    }
    cout << "NO" << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
