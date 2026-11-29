// Example: Big_Int - Library Checker "Addition of Big Integers" (https://judge.yosupo.jp/problem/addition_of_big_integers)
// Task: T cases of signed A, B (4e6 characters in total); print A + B.
// Uses: cin >> BigInt, a + b (add or subtract magnitudes by sign), cout << BigInt.
// Verified: Library Checker addition_of_big_integers official data, all 22 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Big_Int.cpp"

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
    BigInt a, b;
    cin >> a >> b;
    cout << a + b << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
