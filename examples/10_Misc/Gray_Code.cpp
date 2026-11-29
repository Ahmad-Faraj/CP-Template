// Example: Gray_Code - CSES 2205 "Gray Code" (https://cses.fi/problemset/task/2205)
// Task: list all 2^n bit strings of length n so that consecutive strings differ in one bit.
// Uses: gray(i) for i in [0, 2^n), printed as n bits from the most significant.
// Verified: PENDING cses 2205
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Gray_Code.cpp"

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
    for (int i = 0; i < (1LL << n); i++) {
        int g = gray(i);
        string s(n, '0');
        for (int j = 0; j < n; j++)
            if (g >> j & 1) s[n - 1 - j] = '1';
        cout << s << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
