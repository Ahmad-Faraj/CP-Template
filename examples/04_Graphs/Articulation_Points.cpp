// Example: Articulation_Points - CSES 2077 "Necessary Cities" (https://cses.fi/problemset/task/2077)
// Task: list every city whose removal disconnects some pair of cities (connected graph).
// Uses: Articulation_points<> ap(n), add_edge(u, v), solve(), get_articulation_points()
// Verified: CSES AC https://cses.fi/problemset/result/19399283/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Articulation_Points.cpp"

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
    Articulation_points<> ap(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        ap.add_edge(a, b);
    }
    ap.solve();
    set<int> s = ap.get_articulation_points();
    cout << s.size() << endl;
    for (auto &it : s) cout << it << ' ';
    cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
