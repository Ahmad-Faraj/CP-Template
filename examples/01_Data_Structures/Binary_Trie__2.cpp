// Example: Binary_Trie - CSES 1655 "Maximum Xor Subarray" (https://cses.fi/problemset/task/1655)
// Task: the maximum XOR of a non-empty subarray of x_1..x_n (0 <= x_i <= 1e9).
// Uses: Binary_Trie<int> t(29); t.insert(0); t.max_xor(prefix); t.insert(prefix).
// Verified: PENDING cses 1655
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Binary_Trie.cpp"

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
    Binary_Trie<int> trie(29); // 1e9 < 2^30
    trie.insert(0);            // the empty prefix
    int pre = 0, ans = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        pre ^= x;
        ans = max(ans, trie.max_xor(pre)); // subarray (j, i] has XOR pre_i ^ pre_j
        trie.insert(pre);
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
