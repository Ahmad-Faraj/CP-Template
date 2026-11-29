// Example: Mod_Int - Codeforces 1279D "Santa's Bot" (https://codeforces.com/problemset/problem/1279/D)
// Task: probability (mod 998244353) that a random kid / item / receiver triple is valid.
// Uses: ModInt<998244353>: +=, /, *=, inverse(), .val.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1279/399193944
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Mod_Int.cpp"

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
    using M = ModInt<998244353>;
    int n;
    cin >> n;
    vector<vector<int>> lists(n);
    vector<int> cnt(1000001, 0);
    for (auto &l : lists) {
        int k;
        cin >> k;
        l.resize(k);
        for (auto &y : l) cin >> y, cnt[y]++;
    }
    M ans = 0, inv_n = M(n).inverse();
    for (auto &l : lists) {
        M s = 0;
        for (auto y : l) s += cnt[y];
        ans += s / (int)l.size();
    }
    ans *= inv_n * inv_n;
    cout << ans.val << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
