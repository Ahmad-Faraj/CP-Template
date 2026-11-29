// Example: FFT - Library Checker "Multiplication of Big Integers" (https://judge.yosupo.jp/problem/multiplication_of_big_integers)
// Task: T test cases: print A * B for signed decimal integers of up to 2e6 digits.
// Uses: mul_big_int(a, b) on the absolute values (multiply() inside), sign handled outside.
// Verified: Library Checker multiplication_of_big_integers official data, all 20 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/FFT.cpp"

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
    string a, b;
    cin >> a >> b;
    bool neg = false;
    if (a[0] == '-') neg = !neg, a = a.substr(1);
    if (b[0] == '-') neg = !neg, b = b.substr(1);
    string c = mul_big_int(a, b);
    if (neg && c != "0") cout << '-';
    cout << c << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
