// Example: Segment_Tree_Dynamic - CSES 1144 "Salary Queries" (https://cses.fi/problemset/task/1144)
// Task: salaries p; "! k x" sets p[k] = x, "? a b" counts employees with salary in [a, b].
// Uses: Dynamic_Segment_Tree st(1, 1e9) over raw salaries (no compression), st.update(x, +-1),
//       st.query(a, b).
// Verified: CSES AC https://cses.fi/problemset/result/19399201/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Dynamic.cpp"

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
    vector<int> p(n);
    Dynamic_Segment_Tree st(1, 1e9); // st[x] = employees earning x
    for (auto &it : p) cin >> it, st.update(it, 1);
    while (q--) {
        char c;
        int a, b;
        cin >> c >> a >> b;
        if (c == '!') {
            st.update(p[a - 1], -1);
            p[a - 1] = b;
            st.update(b, 1);
        } else
            cout << st.query(a, b) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
