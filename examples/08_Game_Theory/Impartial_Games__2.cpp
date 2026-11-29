// Example: Impartial_Games - CSES 1730 "Nim Game I" (https://cses.fi/problemset/task/1730)
// Task: Nim with n heaps (take any positive amount from one heap, last move wins): first or second?
// Uses: normal_disjunctive_long(piles) (XOR of the heaps != 0), nim_value.
// Verified: PENDING cses 1730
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
    int n;
    cin >> n;
    vector<int> piles(n);
    for (auto &it : piles) cin >> it;
    cout << (normal_disjunctive_long(piles) ? "first" : "second") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
