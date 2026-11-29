// Example: Divisors_And_Factors - Codeforces 1203C "Common Divisors" (https://codeforces.com/problemset/problem/1203/C)
// Task: how many positive integers divide every a[i]?
// Uses: count_divisors(gcd of all a[i]).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1203/399193110
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Divisors_And_Factors.cpp"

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
    int g = 0;
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        g = __gcd(g, v);
    }
    cout << count_divisors(g) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
