// Example: Sparse_Table_2D - Codeforces 713D "Animals and Puzzle" (https://codeforces.com/problemset/problem/713/D)
// Task: 0/1 grid; each query asks for the largest all-ones square inside a given rectangle.
// Uses: SparseTable2D<int32_t> st(dp) (max), st.query(x1, y1, x2, y2), binary search on the side.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/713/399163188
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Sparse_Table_2D.cpp"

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
    // dp[i][j] = side of the largest ones-square with bottom-right corner (i, j).
    // int32_t: the table is n m log n log m cells, long long would not fit in memory.
    vector<vector<int32_t>> dp(n, vector<int32_t>(m, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            int a;
            cin >> a;
            if (a) {
                int up = i ? dp[i - 1][j] : 0, lf = j ? dp[i][j - 1] : 0;
                int dg = (i && j) ? dp[i - 1][j - 1] : 0;
                dp[i][j] = min({up, lf, dg}) + 1;
            }
        }
    SparseTable2D<int32_t> st(dp);
    int q;
    cin >> q;
    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        x1--, y1--, x2--, y2--;
        int lo = 0, hi = min(x2 - x1 + 1, y2 - y1 + 1);
        while (lo < hi) { // side k fits iff some corner in the shrunk rectangle has dp >= k
            int k = (lo + hi + 1) / 2;
            if (st.query(x1 + k - 1, y1 + k - 1, x2, y2) >= k) lo = k;
            else hi = k - 1;
        }
        cout << lo << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
