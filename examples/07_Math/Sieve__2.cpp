// Example: Sieve - CSES 1713 "Counting Divisors" (https://cses.fi/problemset/task/1713)
// Task: n queries x <= 1e6: print the number of divisors of x.
// Uses: Sieve s(1e6); s.factorize(x) -> product of (exponent + 1).
// Verified: PENDING cses 1713
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Sieve.cpp"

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
    Sieve s(1000000);
    int n;
    cin >> n;
    while (n--) {
        int x;
        cin >> x;
        int cnt = 1;
        for (auto [p, e] : s.factorize(x)) cnt *= e + 1;
        cout << cnt << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
