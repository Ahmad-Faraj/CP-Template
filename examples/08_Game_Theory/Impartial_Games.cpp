// Example: Impartial_Games - CSES 1729 "Stick Game" (https://cses.fi/problemset/task/1729)
// Task: a heap of i sticks, a move removes p_j sticks for some allowed p_j; for every i = 1..n
//       print W if the first player wins, else L.
// Uses: compute_grundy(h, moves, dp) (subtraction game, Grundy != 0 means the mover wins).
// Verified: CSES AC https://cses.fi/problemset/result/19524852/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../08_Game_Theory/Impartial_Games.cpp"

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
    int n, k;
    cin >> n >> k;
    vector<int> moves(k);
    for (auto &it : moves) cin >> it;
    vector<int> dp(n + 1, -1);
    compute_grundy(n, moves, dp); // fills dp[0..n] bottom-up in one call
    string ans;
    for (int i = 1; i <= n; i++) ans += dp[i] ? 'W' : 'L';
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
