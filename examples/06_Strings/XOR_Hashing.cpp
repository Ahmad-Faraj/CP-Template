// Example: XOR_Hashing - AtCoder ABC250 E "Prefix Equality" (https://atcoder.jp/contests/abc250/tasks/abc250_e)
// Task: for each query (x, y): is the set of a[1..x] equal to the set of b[1..y]?
// Uses: XorHashing h; h.prefix(a), h.prefix(b) from the same object, compare pa[x-1] == pb[y-1].
// Verified: AtCoder AC https://atcoder.jp/contests/abc250/submissions/80945855
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/XOR_Hashing.cpp"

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
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (auto &it : a) cin >> it;
    for (auto &it : b) cin >> it;
    XorHashing h;
    auto pa = h.prefix(a), pb = h.prefix(b);
    int q;
    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << (pa[x - 1] == pb[y - 1] ? "Yes" : "No") << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
