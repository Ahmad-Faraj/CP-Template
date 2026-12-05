// Example: Exponentiation - CSES 1712 "Exponentiation II" (https://cses.fi/problemset/task/1712)
// Task: n queries: print a^(b^c) mod 1e9+7.
// Uses: pow_mod twice; the inner exponent is reduced mod 1e9+6 (Fermat).
// Verified: CSES AC https://cses.fi/problemset/result/19526423/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Exponentiation.cpp"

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
    const int MOD = 1e9 + 7;
    int a, b, c;
    cin >> a >> b >> c;
    cout << pow_mod(a, pow_mod(b, c, MOD - 1), MOD) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
