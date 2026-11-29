// Example: Inversions - Codeforces 986B "Petr and Permutations" (https://codeforces.com/problemset/problem/986/B)
// Task: a permutation came from 3n (Petr) or 7n + 1 (Alex) random swaps; say whose it is.
// Uses: count_inversions(a); each swap flips the inversion parity, so compare it with n's parity.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/986/399163796
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Inversions.cpp"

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
    cout << (count_inversions(a) % 2 == n % 2 ? "Petr" : "Um_nik") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
