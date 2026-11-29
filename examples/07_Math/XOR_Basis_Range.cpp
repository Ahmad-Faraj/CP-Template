// Example: XOR_Basis_Range - AtCoder ABC223 H "Xor Query" (https://atcoder.jp/contests/abc223/tasks/abc223_h)
// Task: Q queries (l, r, x): can some non-empty subset of a[l..r] XOR to x?
// Uses: offline by r: b.add(a[i], i) up to r, then b.can_make_from(x, l).
// Verified: AtCoder AC https://atcoder.jp/contests/abc223/submissions/80945912
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/XOR_Basis_Range.cpp"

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
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto &it : a) cin >> it;
    vector<array<int, 4>> qs(q); // r, l, x, id (0-based)
    for (int i = 0; i < q; i++) {
        int l, r, x;
        cin >> l >> r >> x;
        qs[i] = {r - 1, l - 1, x, i};
    }
    sort(all(qs));
    XOR_Basis_Range<int, 60> b;
    vector<bool> ans(q);
    int added = 0;
    for (auto &[r, l, x, id] : qs) {
        while (added <= r) b.add(a[added], added), added++;
        ans[id] = b.can_make_from(x, l);
    }
    for (int i = 0; i < q; i++) cout << (ans[i] ? "Yes" : "No") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
