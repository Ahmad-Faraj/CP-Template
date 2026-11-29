// Example: LDE_N_Vars - AtCoder ABC340 F "S = 1" (https://atcoder.jp/contests/abc340/tasks/abc340_f)
// Task: integer point (A, B) making triangle (0,0), (X,Y), (A,B) of area 1, i.e. |X*B - Y*A| = 2.
// Uses: find_any_solution(X, -Y, 2, B, A, g) (the 2-variable overload).
// Verified: PENDING atcoder abc340_f
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/LDE_N_Vars.cpp"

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
    int X, Y;
    cin >> X >> Y;
    int A, B, g;
    // X*B + (-Y)*A = 2; |B|, |A| <= 2 * 1e17 / g fits the 1e18 bound
    if (!find_any_solution(X, -Y, 2, B, A, g)) cout << -1 << endl;
    else cout << A << ' ' << B << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
