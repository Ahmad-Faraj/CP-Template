// Example: Suffix_Array_Integers - Library Checker "Number of Substrings" (https://judge.yosupo.jp/problem/number_of_substrings)
// Task: count the distinct non-empty substrings of s.
// Uses: SuffixArray sa(v) on v[i] = s[i] - 'a' + 1 (values >= 1); sa.p, sa.lcp.
// Verified: Library Checker number_of_substrings official data, all 24 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Suffix_Array_Integers.cpp"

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
    int n = s.size();
    vector<int> v(n);
    for (int i = 0; i < n; i++) v[i] = s[i] - 'a' + 1;
    SuffixArray sa(v);
    // each suffix adds its length minus the part shared with the previous suffix in sorted order
    int ans = 0;
    for (int r = 1; r < sa.n; r++) ans += (n - sa.p[r]) - sa.lcp[r];
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
