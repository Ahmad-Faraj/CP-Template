// Example: KMP - Codeforces 126B "Password" (https://codeforces.com/problemset/problem/126/B)
// Task: longest substring that is a prefix, a suffix, and also occurs strictly inside s.
// Uses: KMP k(s); k.get_prefixes() (borders); k.count()[len] (occurrences of each prefix in s).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/126/399164717
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/KMP.cpp"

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
    KMP k(s);
    auto cnt = k.count();
    auto b = k.get_prefixes(); // borders increasing, then |s|
    // a border seen >= 3 times is a prefix, a suffix and somewhere in the middle
    for (int i = (int)b.size() - 2; i >= 0; i--)
        if (cnt[b[i]] >= 3) {
            cout << s.substr(0, b[i]) << endl;
            return;
        }
    cout << "Just a legend" << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
