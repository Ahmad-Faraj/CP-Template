// Example: Euler_Phi - Codeforces 1295D "Same GCDs" (https://codeforces.com/problemset/problem/1295/D)
// Task: count x in [0, m) with gcd(a, m) = gcd(a + x, m).
// Uses: phi(m / gcd(a, m)).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1295/399193222
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Euler_Phi.cpp"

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
    int a, m;
    cin >> a >> m;
    cout << phi(m / __gcd(a, m)) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
