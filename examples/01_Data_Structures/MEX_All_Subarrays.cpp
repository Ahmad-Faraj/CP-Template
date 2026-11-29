// Example: MEX_All_Subarrays - Codeforces 1436E "Complicated Computations" (https://codeforces.com/problemset/problem/1436/E)
// Task: values 1..n; the MEX (smallest missing POSITIVE) of the MEXes of all non-empty subarrays.
// Uses: mex_of_subarray_mexes(a) on a[i] - 1, then + 1 (shift to the 0-based mex).
// Verified: PENDING cf 1436E
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/MEX_All_Subarrays.cpp"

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
    for (auto &it : a) {
        cin >> it;
        it--; // positive mex over 1..n == 1 + usual mex over 0..n-1
    }
    cout << mex_of_subarray_mexes(a) + 1 << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
