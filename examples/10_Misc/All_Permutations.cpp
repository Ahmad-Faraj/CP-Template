// Example: All_Permutations - CSES 1622 "Creating Strings" (https://cses.fi/problemset/task/1622)
// Task: print the number of distinct rearrangements of a string, then all of them in sorted order.
// Uses: all_permutations(s, visit) on a string with repeated letters.
// Verified: PENDING cses 1622
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/All_Permutations.cpp"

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
    vector<string> res;
    all_permutations(s, [&](const string &p) { res.push_back(p); });
    cout << res.size() << endl;
    for (auto &it : res) cout << it << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
