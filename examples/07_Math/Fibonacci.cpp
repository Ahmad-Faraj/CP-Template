// Example: Fibonacci - CSES 1722 "Fibonacci Numbers" (https://cses.fi/problemset/task/1722)
// Task: print F(n) mod 1e9+7 for n <= 1e18.
// Uses: fib(n) (2x2 matrix power, MOD defaults to 1e9+7).
// Verified: PENDING cses 1722
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Fibonacci.cpp"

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
    cout << fib(n) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
