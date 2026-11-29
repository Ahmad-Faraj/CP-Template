// Example: Suffix_Array - Library Checker "Suffix Array" (https://judge.yosupo.jp/problem/suffixarray)
// Task: print the start positions of the suffixes of s in sorted order.
// Uses: SuffixArray sa(s); sa.p[1..|s|] (sa.p[0] is the empty suffix, skip it).
// Verified: Library Checker suffixarray official data, all 50 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Suffix_Array.cpp"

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
    SuffixArray sa(s);
    for (int r = 1; r < sa.n; r++) cout << sa.p[r] << " \n"[r == sa.n - 1];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
