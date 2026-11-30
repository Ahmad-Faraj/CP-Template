// Monge DP: SMAWK row minima of a totally monotone matrix, and the 1D1D DP
//           dp[j] = min over i < j of dp[i] + w(i, j) for a Monge (quadrangle-inequality) cost w.
// Use when: "split the array into segments, cost of a segment is w(l, r)", any number of
//           segments, w convex in length / sums of squares / "cost(i, j) satisfies QI", row minima
//           of an n x m matrix whose argmin moves right as the row index grows.
// Usage: vector<int> arg = Monge_DP::smawk(n, m, [&](int i, int j) { return A(i, j); });
//        vector<ll> dp = Monge_DP::one_d(n, dp0, [&](int i, int j) { return w(i, j); });
//        vector<ll> dp = Monge_DP::one_d_dc(n, dp0, w);  // same answer, D&C over halves
//        // dp[0] = dp0; dp[j] for j = 1..n; w(i, j) is only called with 0 <= i < j <= n
//        // max version: negate w (and dp0), call, negate the result
// Handles: ties (smawk returns the leftmost argmin), n = 0, m = 1.
// Time: smawk O(n + m) calls of A; one_d O(n log n); one_d_dc O(n log^2 n)
// Indexing: 0-based rows/cols for smawk; dp indices 0..n (segment (i, j] = elements i+1..j)
// Note: needs w(a, c) + w(b, d) <= w(a, d) + w(b, c) for a <= b <= c <= d; if unsure, check a few
//       values with brute force. A constant INF for forbidden (i, j) (e.g. length > L) is NOT
//       Monge and gives wrong dp (both one_d and one_d_dc): add C * max(0, j - i - L) instead.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Monge_DP {
    // leftmost argmin of each row; requires argmin(row i) <= argmin(row i + 1)
    template <class F> static vector<int> smawk(int n, int m, F A) {
        function<vector<int>(const vector<int> &, const vector<int> &)> rec =
            [&](const vector<int> &row, const vector<int> &col) -> vector<int> {
            int r = row.size();
            if (r == 0) return {};
            vector<int> c2; // reduce: keep at most r candidate columns
            for (int c : col) {
                while (!c2.empty() && A(row[c2.size() - 1], c2.back()) > A(row[c2.size() - 1], c))
                    c2.pop_back();
                if ((int)c2.size() < r) c2.push_back(c);
            }
            vector<int> odd;
            for (int i = 1; i < r; i += 2) odd.push_back(row[i]);
            vector<int> sub = rec(odd, c2), ans(r);
            for (int i = 0; i < (int)sub.size(); i++) ans[2 * i + 1] = sub[i];
            for (int i = 0, j = 0; i < r; i += 2) {
                ans[i] = c2[j];
                int end = i + 1 == r ? c2.back() : ans[i + 1];
                while (c2[j] != end) {
                    j++;
                    if (A(row[i], ans[i]) > A(row[i], c2[j])) ans[i] = c2[j];
                }
            }
            return ans;
        };
        vector<int> row(n), col(m);
        iota(row.begin(), row.end(), 0), iota(col.begin(), col.end(), 0);
        if (m == 0) return vector<int>(n, -1);
        return rec(row, col);
    }

    // online 1D1D with a stack of (first j, best i) segments + binary search
    template <class W> static vector<ll> one_d(int n, ll dp0, W w) {
        vector<ll> dp(n + 1, 0);
        dp[0] = dp0;
        vector<pair<int, int>> seg = {{1, 0}}; // for j >= first, candidate i is best so far
        auto val = [&](int i, int j) { return dp[i] + w(i, j); };
        for (int x = 1; x <= n; x++) {
            int k = prev(upper_bound(seg.begin(), seg.end(), make_pair(x, INT_MAX)))->second;
            dp[x] = val(k, x);
            if (x == n) break;
            while (!seg.empty() && seg.back().first > x &&
                   val(x, seg.back().first) <= val(seg.back().second, seg.back().first))
                seg.pop_back();
            if (seg.empty()) {
                seg.push_back({x + 1, x});
                continue;
            }
            int lo = max(seg.back().first, x + 1), hi = n + 1, old = seg.back().second;
            while (lo < hi) { // first j where x beats old
                int mid = (lo + hi) / 2;
                if (val(x, mid) <= val(old, mid)) hi = mid;
                else lo = mid + 1;
            }
            if (lo <= n) seg.push_back({lo, x});
        }
        return dp;
    }

    // divide and conquer on j: left half finished, then relax the right half by monotone argmin
    template <class W> static vector<ll> one_d_dc(int n, ll dp0, W w) {
        const ll INF = LLONG_MAX;
        vector<ll> dp(n + 1, INF);
        dp[0] = dp0;
        function<void(int, int, int, int)> relax = [&](int jl, int jr, int il, int ir) {
            if (jl > jr) return;
            int jm = (jl + jr) / 2, best = il;
            ll bv = INF;
            for (int i = il; i <= min(ir, jm - 1); i++) {
                ll v = dp[i] + w(i, jm);
                if (v < bv) bv = v, best = i;
            }
            dp[jm] = min(dp[jm], bv);
            relax(jl, jm - 1, il, best);
            relax(jm + 1, jr, best, ir);
        };
        function<void(int, int)> go = [&](int l, int r) {
            if (l == r) return;
            int mid = (l + r) / 2;
            go(l, mid);
            relax(mid + 1, r, l, mid);
            go(mid + 1, r);
        };
        if (n > 0) go(0, n);
        return dp;
    }
};
