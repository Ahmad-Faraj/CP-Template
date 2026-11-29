// Example: Manacher - Library Checker "Enumerate Palindromes" (https://judge.yosupo.jp/problem/enumerate_palindromes)
// Task: for each of the 2n - 1 centres (chars and gaps) print the longest palindrome length there.
// Uses: manacher m(s); m.getLongest(c, true) at char c, m.getLongest(c, false) between c, c + 1.
// Verified: Library Checker enumerate_palindromes official data, all 24 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Manacher.cpp"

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
    manacher m(s);
    for (int i = 0; i < 2 * n - 1; i++) {
        int len = i % 2 == 0 ? m.getLongest(i / 2, true) : m.getLongest(i / 2, false);
        cout << len << " \n"[i == 2 * n - 2];
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
