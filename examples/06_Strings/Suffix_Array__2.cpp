// Example: Suffix_Array - Library Checker "Number of Substrings" (https://judge.yosupo.jp/problem/number_of_substrings)
// Task: count the distinct non-empty substrings of s.
// Uses: SuffixArray sa(s); sa.distinct_substrings() (sum of suffix lengths minus the LCP array).
// Verified: Library Checker number_of_substrings official data, all 24 tests AC (local, 2x TL)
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
    cout << sa.distinct_substrings() << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
