// Example: Booth - CSES 1110 "Minimal Rotation" (https://cses.fi/problemset/task/1110)
// Task: print the lexicographically smallest rotation of a string.
// Uses: least_rotation(s).
// Verified: CSES AC https://cses.fi/problemset/result/19399145/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Booth.cpp"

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
    string s;
    cin >> s;
    cout << least_rotation(s) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
