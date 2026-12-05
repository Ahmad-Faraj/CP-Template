// Example: MO - Codeforces 86D "Powerful array" (https://codeforces.com/problemset/problem/86/D)
// Task: for each query [l, r], print the sum over values s of K_s^2 * s, K_s = count of s in a[l..r].
// Uses: MO mo(a, max_val) (the default add/remove is this statistic), mo.add_query(l, r), mo.run().
// Judge: CF 86D TLE test 54 https://codeforces.com/problemset/submission/86/400956032
// Known timing limitation retained at owner request; local tests also check repeated run().
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/MO.cpp"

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
    MO mo(a, 1e6); // a[i] <= 1e6 indexes cnt directly
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        mo.add_query(l - 1, r - 1);
    }
    for (auto &it : mo.run()) cout << it << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
