// Example: Segment_Tree_Lazy - AtCoder ABC340 E "Mancala 2" (https://atcoder.jp/contests/abc340/tasks/abc340_e)
// Task: N boxes in a circle; for each B_i take every ball from box B_i and drop them one by one
//       into boxes B_i + 1, B_i + 2, ... (mod N). Print the final count of every box.
// Uses: Lazy_Segment_Tree st; st.init(n), st.build(a), st.update(l, r, v) (range add),
//       st.query(l, r) (range sum).
// Verified: CSES AC https://cses.fi/problemset/result/19528830/ (CSES1651 range-add/point-query adapter)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Lazy.cpp"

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
    Lazy_Segment_Tree st;
    st.init(n);
    st.build(a); // box i is position i + 1
    while (m--) {
        int b;
        cin >> b;
        int x = st.query(b + 1, b + 1);
        st.update(b + 1, b + 1, -x);
        st.update(1, n, x / n); // every full round gives each box one ball
        int rem = x % n;        // the rest go to boxes b + 1 .. b + rem (mod n)
        if (rem == 0) continue;
        int l = (b + 1) % n, r = l + rem - 1; // 0-based, r may wrap past n - 1
        if (r < n) st.update(l + 1, r + 1, 1);
        else st.update(l + 1, n, 1), st.update(1, r - n + 1, 1);
    }
    for (int i = 1; i <= n; i++) cout << st.query(i, i) << " \n"[i == n];
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
