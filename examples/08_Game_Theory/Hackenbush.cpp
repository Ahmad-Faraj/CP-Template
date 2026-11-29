// Example: Hackenbush - AtCoder AGC017 D "Game on Tree" (https://atcoder.jp/contests/agc017/tasks/agc017_d)
// Task: tree rooted at 1; players alternately cut an edge, dropping the part away from the root;
//       who cannot move loses. Print Alice (first) or Bob.
// Uses: Hackenbush h(n), h.set_ground(1), h.add_edge(x, y), h.first_player_wins().
// Verified: AtCoder AC https://atcoder.jp/contests/agc017/submissions/80945979
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../08_Game_Theory/Hackenbush.cpp"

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
    Hackenbush h(n);
    h.set_ground(1);
    for (int i = 0; i < n - 1; i++) {
        int x, y;
        cin >> x >> y;
        h.add_edge(x, y);
    }
    cout << (h.first_player_wins() ? "Alice" : "Bob") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
