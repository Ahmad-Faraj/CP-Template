// Example: XOR_Basis - Codeforces 959F "Mahmoud and Ehab and yet another xor task" (https://codeforces.com/problemset/problem/959/F)
// Task: Q queries (l, x): how many subsets of the first l elements XOR to x (mod 1e9+7)?
// Uses: offline by l: b.add(a[i]), b.can_make(x), b.count - b.rank (free elements).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/959/399194105
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/XOR_Basis.cpp"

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
    const int MD = 1e9 + 7;
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    vector<array<int, 3>> qs(q);
    for (int i = 0; i < q; i++) cin >> qs[i][0] >> qs[i][1], qs[i][2] = i;
    sort(all(qs));
    vector<int> pw(n + 1, 1);
    for (int i = 1; i <= n; i++) pw[i] = pw[i - 1] * 2 % MD;
    XOR_Basis<int, 20> b;
    vector<int> ans(q);
    int added = 0;
    for (auto &[l, x, id] : qs) {
        while (added < l) b.add(a[added++]);
        ans[id] = b.can_make(x) ? pw[b.count - b.rank] : 0;
    }
    for (auto it : ans) cout << it << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
