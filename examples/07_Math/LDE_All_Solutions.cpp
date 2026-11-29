// Example: LDE_All_Solutions - Codeforces 710D "Two Arithmetic Progressions" (https://codeforces.com/problemset/problem/710/D)
// Task: count x in [L, R] with x = a1*k + b1 = a2*l + b2 for some k, l >= 0.
// Uses: find_all_solutions(a1, -a2, b2 - b1, kmin, kmax, lmin, lmax).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/710/399193544
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/LDE_All_Solutions.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

int floor_div(int a, int b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }
int ceil_div(int a, int b) { return -floor_div(-a, b); }

void solve() {
    int a1, b1, a2, b2, L, R;
    cin >> a1 >> b1 >> a2 >> b2 >> L >> R;
    int lo = max(L, max(b1, b2)), hi = R;
    if (lo > hi) {
        cout << 0 << endl;
        return;
    }
    // x = a1*k + b1 = a2*l + b2  ->  a1*k - a2*l = b2 - b1, with k, l boxed by [lo, hi]
    int kmin = ceil_div(lo - b1, a1), kmax = floor_div(hi - b1, a1);
    int lmin = ceil_div(lo - b2, a2), lmax = floor_div(hi - b2, a2);
    cout << find_all_solutions(a1, -a2, b2 - b1, kmin, kmax, lmin, lmax) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
