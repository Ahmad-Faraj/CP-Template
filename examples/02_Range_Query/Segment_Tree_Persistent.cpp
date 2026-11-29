// Example: Segment_Tree_Persistent - Library Checker "Static Range Count Distinct" (https://judge.yosupo.jp/problem/static_range_count_distinct)
// Task: static array a; each query "l r" asks how many distinct values a[l], ..., a[r - 1] hold.
// Uses: PST<int> t(0, n), t.update(p, v) (one version per prefix), t.get(ver, p),
//       t.query(l, r, ver).
// Verified: Library Checker static_range_count_distinct official data, all 11 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Persistent.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

// a[i] (1-based) is the first of its value in [l, r] iff prev[i] < l, so
// distinct(l, r) = #{i <= r : prev[i] < l} - #{i <= l - 1} = count in version r - (l - 1).
void solve() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    PST<int> t(0, max(n, 1LL)); // positions are prev values 0..n
    map<int, int> last;
    for (int i = 1; i <= n; i++) {
        int p = last.count(a[i]) ? last[a[i]] : 0;
        t.update(p, t.get(i - 1, p) + 1); // version i = prefix 1..i
        last[a[i]] = i;
    }
    while (q--) {
        int l, r;
        cin >> l >> r; // [l, r) 0-based = [l + 1, r] 1-based
        cout << t.query(0, l, r) - l << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
