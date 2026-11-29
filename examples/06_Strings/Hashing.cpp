// Example: Hashing - Codeforces 271D "Good Substrings" (https://codeforces.com/problemset/problem/271/D)
// Task: count distinct substrings of s that contain at most k bad letters.
// Uses: Hash<> h(s); h.sub(l, r) (1-based), deduplicated together with the length.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/271/399160539
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Hashing.cpp"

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
    string s, good;
    int k;
    cin >> s >> good >> k;
    int n = s.size();
    Hash<> h(s);
    vector<tuple<int, int, int>> v; // {length, hash1, hash2}
    for (int l = 1; l <= n; l++) {
        int bad = 0;
        for (int r = l; r <= n; r++) {
            bad += good[s[r - 1] - 'a'] == '0';
            if (bad > k) break;
            auto [h1, h2] = h.sub(l, r);
            v.emplace_back(r - l + 1, h1, h2);
        }
    }
    sort(all(v));
    cout << unique(all(v)) - v.begin() << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
