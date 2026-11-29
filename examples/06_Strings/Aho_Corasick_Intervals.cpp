// Example: Aho_Corasick_Intervals - CSES 1731 "Word Combinations" (https://cses.fi/problemset/task/1731)
// Task: number of ways to write the string as a concatenation of dictionary words, mod 1e9+7.
// Uses: Aho ac(words); ac.search(s, words) -> every word occurrence as [l, r], sorted by r.
// Verified: CSES AC https://cses.fi/problemset/result/19399339/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Aho_Corasick_Intervals.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

const int MOD = 1e9 + 7;

void solve() {
    string s;
    int k;
    cin >> s >> k;
    vector<string> w(k);
    for (auto &it : w) cin >> it;
    Aho ac(w);
    auto iv = ac.search(s, w);
    // dp[i] = ways to build s[0..i-1]; intervals come sorted by their end
    vector<int> dp(s.size() + 1, 0);
    dp[0] = 1;
    for (auto &[l, r] : iv) dp[r + 1] = (dp[r + 1] + dp[l]) % MOD;
    cout << dp[s.size()] << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
