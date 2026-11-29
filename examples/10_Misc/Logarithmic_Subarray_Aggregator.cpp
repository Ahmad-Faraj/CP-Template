// Example: Logarithmic_Subarray_Aggregator - Codeforces 243A "The Brand New Function" (https://codeforces.com/problemset/problem/243/A)
// Task: how many distinct values does the bitwise OR of a subarray take?
// Uses: subarray_counts(a, op) with op = OR; the answer is the number of keys.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/243/399159890
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Logarithmic_Subarray_Aggregator.cpp"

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
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    auto cnt = subarray_counts(a, [](int x, int y) { return x | y; });
    cout << cnt.size() << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
