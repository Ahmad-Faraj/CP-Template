// Example: Bases - AtCoder ABC186 C "Unlucky 7" (https://atcoder.jp/contests/abc186/tasks/abc186_c)
// Task: count the integers in 1..N that have no digit 7 in base 10 and no digit 7 in base 8.
// Uses: decimal_to_any_base(i, 10) and decimal_to_any_base(i, 8).
// Verified: PENDING atcoder abc186_c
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
    int n;
    cin >> n;
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        string d = decimal_to_any_base(i, 10), o = decimal_to_any_base(i, 8);
        if (d.find('7') == string::npos && o.find('7') == string::npos) ans++;
    }
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
