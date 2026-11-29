// Example: Bases - AtCoder ABC220 B "Base K" (https://atcoder.jp/contests/abc220/tasks/abc220_b)
// Task: A and B are written in base K (2 <= K <= 10); print A * B in base 10.
// Uses: any_base_to_decimal(s, K) on both numbers.
// Verified: PENDING atcoder abc220_b
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Bases.cpp"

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
    int k;
    string a, b;
    cin >> k >> a >> b;
    cout << any_base_to_decimal(a, k) * any_base_to_decimal(b, k) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
