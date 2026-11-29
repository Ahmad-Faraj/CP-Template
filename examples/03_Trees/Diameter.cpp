// Example: Diameter - Codeforces 1294F "Three Paths on a Tree" (https://codeforces.com/problemset/problem/1294/F)
// Task: pick 3 distinct vertices maximising the number of edges covered by their pairwise paths.
// Uses: Tree_Diameter T(n); T.add_edge; T.path() (both ends), then multi-source BFS from the path.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1294/399157990
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../03_Trees/Diameter.cpp"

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
    Tree_Diameter T(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        T.add_edge(u, v);
    }
    vector<int> p = T.path();
    int a = p.back(), b = p.front(), len = (int)p.size() - 1;
    // the third vertex: the one farthest from the diameter path
    vector<int> d(n + 1, -1);
    queue<int> q;
    for (auto &it : p) d[it] = 0, q.push(it);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto &v : T.adj[u])
            if (d[v] == -1) d[v] = d[u] + 1, q.push(v);
    }
    int c = -1;
    for (int i = 1; i <= n; i++)
        if (i != a && i != b && (c == -1 || d[i] > d[c])) c = i;
    cout << len + d[c] << endl;
    cout << a << ' ' << b << ' ' << c << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
