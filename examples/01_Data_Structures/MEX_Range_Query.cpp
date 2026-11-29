// Example: MEX_Range_Query - AtCoder ABC194 E "Mex Min" (https://atcoder.jp/contests/abc194/tasks/abc194_e)
// Task: the minimum, over all windows of length m, of the window's mex.
// Uses: mex_queries(a, qs) with qs = every window [i, i + m - 1].
// Verified: AtCoder AC https://atcoder.jp/contests/abc194/submissions/80945766
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/MEX_Range_Query.cpp"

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
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    vector<pair<int, int>> qs;
    for (int i = 0; i + m - 1 < n; i++) qs.push_back({i, i + m - 1});
    vector<int> res = mex_queries(a, qs);
    cout << *min_element(all(res)) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
