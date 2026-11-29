// Example: MEX_With_Updates - Codeforces 1294D "MEX maximizing" (https://codeforces.com/problemset/problem/1294/D)
// Task: append y_j one by one (each may move by +-x any times); print the best mex after each.
// Uses: Mex m(vector<int>(q, -1)); m.update(i, v); m.mex().
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1294/399157687
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/MEX_With_Updates.cpp"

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
    int q, x;
    cin >> q >> x;
    Mex m(vector<int>(q, -1)); // q empty slots; slot i gets the i-th value
    vector<int> cnt(x, 0);
    for (int i = 0; i < q; i++) {
        int y;
        cin >> y;
        int r = y % x;
        int v = r + x * cnt[r]++; // the smallest unused value with this remainder
        if (v <= q) m.update(i, v);
        cout << m.mex() << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
