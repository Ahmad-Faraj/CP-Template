// Use when:
//   - merge two DP rows: best cost when k items are split between two groups
//   - tree / group knapsack where one side's cost-by-count array is convex
//   - $c_k = \min_{i+j=k} a_i + b_j$ with n, m up to ~2e5
// Note: use INF = 1e18 (not LLONG_MAX) for impossible. Max: b steps never increase, negate.
// Note: only works if b's steps never decrease (b = {0, 2, 5}: steps 2, 3; k^2 works).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Min_Plus_Convex {
    // returns c, a and b both convex, O(n + m)
    static vector<ll> convex_convex(const vector<ll> &a, const vector<ll> &b) {
        int n = a.size(), m = b.size();
        if (!n || !m) return {};
        vector<ll> c(n + m - 1);
        c[0] = a[0] + b[0];
        int i = 0, j = 0;
        for (int k = 1; k < n + m - 1; k++) {
            if (j == m - 1 || (i < n - 1 && a[i + 1] - a[i] < b[j + 1] - b[j])) {
                c[k] = c[k - 1] + a[i + 1] - a[i];
                i++;
            } else {
                c[k] = c[k - 1] + b[j + 1] - b[j];
                j++;
            }
        }
        return c;
    }

    // returns c, b convex, a anything, O((n + m) log n)
    static vector<ll> convex_any(const vector<ll> &a, const vector<ll> &b) {
        int n = a.size(), m = b.size();
        if (!n || !m) return {};
        int H = n + m - 1;
        vector<ll> c(H);
        // row k, column i (index into a): value a[i] + b[k - i]; best column is monotone in k
        auto val = [&](int k, int i) { return a[i] + b[k - i]; };
        // better(k, j, t), j < t: is column t at least as good as column j in row k
        auto better = [&](int k, int j, int t) {
            if (k < t) return false;
            if (k - j >= m) return true;
            return val(k, j) >= val(k, t);
        };
        // iterative divide and conquer over rows [r1, r2) with columns [c1, c2)
        vector<array<int, 4>> st = {{0, H, 0, n}};
        while (!st.empty()) {
            auto [r1, r2, c1, c2] = st.back();
            st.pop_back();
            if (r1 >= r2) continue;
            int r = (r1 + r2) / 2, best = c1;
            for (int t = c1 + 1; t < c2; t++)
                if (better(r, best, t)) best = t;
            c[r] = val(r, best);
            st.push_back({r1, r, c1, best + 1});
            st.push_back({r + 1, r2, best, c2});
        }
        return c;
    }

    // returns c, any a and b, O(n m) (for checking)
    static vector<ll> naive(const vector<ll> &a, const vector<ll> &b) {
        int n = a.size(), m = b.size();
        if (!n || !m) return {};
        vector<ll> c(n + m - 1, LLONG_MAX);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) c[i + j] = min(c[i + j], a[i] + b[j]);
        return c;
    }
};
