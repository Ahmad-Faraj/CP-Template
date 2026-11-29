// Example: Hashing_Lazy_Segment_Tree - Codeforces 580E "Kefa and Watch" (https://codeforces.com/problemset/problem/580/E)
// Task: digit string; "1 l r c" sets s[l..r] = c, "2 l r d": is d a period of s[l..r]?
// Uses: Hash_LazySegmentTree<> st(n, s); st.update(l, r, c); st.equal(l, r - d, l + d, r).
// Verified: PENDING cf 580E
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Hashing_Lazy_Segment_Tree.cpp"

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
    int n, m, k;
    string s;
    cin >> n >> m >> k >> s;
    for (auto &it : s) it = 'a' + (it - '0'); // the template wants 'a'..'z'
    Hash_LazySegmentTree<> st(n, s);
    for (int q = m + k; q--;) {
        int type, l, r, x;
        cin >> type >> l >> r >> x;
        if (type == 1) st.update(l, r, char('a' + x));
        else {
            // d is a period of s[l..r] <=> s[l..r-d] == s[l+d..r]
            bool ok = x == r - l + 1 || st.equal(l, r - x, l + x, r);
            cout << (ok ? "YES" : "NO") << endl;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
