// Example: SOS - Codeforces 383E "Vowels" (https://codeforces.com/problemset/problem/383/E)
// Task: XOR over all 2^24 vowel sets of (number of 3-letter words with a vowel in the set)^2.
// Uses: sum_over_subsets(f): words avoiding set s = f[~s], so words hitting s = n - f[~s].
// Verified: Codeforces AC https://codeforces.com/problemset/submission/383/399161211
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/SOS.cpp"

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
    vector<int32_t> f(1 << 24, 0); // 64 MB as int32_t
    for (int i = 0; i < n; i++) {
        string w;
        cin >> w;
        int m = 0;
        for (int j = 0; j < 3; j++) m |= 1 << (w[j] - 'a');
        f[m]++;
    }
    sum_over_subsets(f);
    const int FULL = (1 << 24) - 1;
    int ans = 0;
    for (int s = 0; s <= FULL; s++) {
        int c = n - f[FULL ^ s];
        ans ^= c * c;
    }
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
