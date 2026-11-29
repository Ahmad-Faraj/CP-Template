// Example: Wythoff - Luogu P2252 "[SHOI2002] Qu Shi Zi You Xi (Wythoff template)" (https://www.luogu.com.cn/problem/P2252)
// Task: two piles a, b; a move takes any amount from one pile or the same amount from both;
//       print 1 if the first player wins, else 0.
// Uses: is_wythoff_losing(a, b).
// Verified: PENDING luogu P2252
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../08_Game_Theory/Wythoff.cpp"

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
    int a, b;
    cin >> a >> b;
    cout << (is_wythoff_losing(a, b) ? 0 : 1) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
