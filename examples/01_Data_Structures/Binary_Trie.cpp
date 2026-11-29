// Example: Binary_Trie - Library Checker "Set Xor-Min" (https://judge.yosupo.jp/problem/set_xor_min)
// Task: keep a set S of x < 2^30; insert x, erase x, or print min over v in S of (v ^ x).
// Uses: Binary_Trie<int> t(29); t.search(x); t.insert(x); t.erase(x); t.min_xor(x).
// Verified: Library Checker set_xor_min official data, all 12 tests AC (local, 2x TL)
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
    int q;
    cin >> q;
    Binary_Trie<int> trie(29); // bits 29..0
    while (q--) {
        int type, x;
        cin >> type >> x;
        if (type == 0) {
            if (!trie.search(x)) trie.insert(x); // S is a set, not a multiset
        } else if (type == 1) {
            if (trie.search(x)) trie.erase(x);
        } else {
            cout << trie.min_xor(x) << endl;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
