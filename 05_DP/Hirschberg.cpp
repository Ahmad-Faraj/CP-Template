// Use when:
//   - print the LCS / edit steps but n m cells do not fit in memory (n, m ~2e4..5e4)
//   - edit distance with custom insert / delete / replace costs, and you need the steps

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Hirschberg {
    // returns {min cost, ops} with costs ins, del, sub(x, y); ops: (i, j) aligned,
    // (i, -1) delete s[i], (-1, j) insert t[j]. Edit distance: 1, 1, x != y
    template <class S, class F>
    static pair<ll, vector<pair<int, int>>> align(const S &s, const S &t, ll ins, ll del, F sub) {
        vector<pair<int, int>> ops;
        int m = t.size();
        vector<ll> f(m + 1), g(m + 1);
        // last row of the DP of s[a, b) against t[c, d), forward (rev = false) or both reversed
        auto row = [&](int a, int b, int c, int d, bool rev, vector<ll> &out) {
            int w = d - c;
            for (int j = 0; j <= w; j++) out[j] = ins * j;
            for (int k = 0; k < b - a; k++) {
                int i = rev ? b - 1 - k : a + k;
                ll diag = out[0];
                out[0] += del;
                for (int j = 1; j <= w; j++) {
                    int tj = rev ? d - j : c + j - 1;
                    ll v = min({diag + sub(s[i], t[tj]), out[j] + del, out[j - 1] + ins});
                    diag = out[j], out[j] = v;
                }
            }
        };
        function<void(int, int, int, int)> rec = [&](int a, int b, int c, int d) {
            if (a == b) {
                for (int j = c; j < d; j++) ops.push_back({-1, j});
                return;
            }
            if (b - a == 1) { // one element of s: align it to the best t[j] or delete it
                ll best = del + ins * (d - c);
                int at = -1;
                for (int j = c; j < d; j++) {
                    ll v = sub(s[a], t[j]) + ins * (d - c - 1);
                    if (v < best) best = v, at = j;
                }
                if (at < 0) {
                    ops.push_back({a, -1});
                    for (int j = c; j < d; j++) ops.push_back({-1, j});
                } else {
                    for (int j = c; j < d; j++)
                        ops.push_back({j == at ? a : -1, j});
                }
                return;
            }
            int mid = (a + b) / 2, w = d - c;
            row(a, mid, c, d, false, f);
            row(mid, b, c, d, true, g);
            int split = 0;
            ll best = LLONG_MAX;
            for (int j = 0; j <= w; j++)
                if (f[j] + g[w - j] < best) best = f[j] + g[w - j], split = j;
            rec(a, mid, c, c + split);
            rec(mid, b, c + split, d);
        };
        rec(0, s.size(), 0, m);
        ll cost = 0;
        for (auto [i, j] : ops) cost += i < 0 ? ins : j < 0 ? del : sub(s[i], t[j]);
        return {cost, ops};
    }

    // returns {LCS length, pairs (i, j) with s[i] == t[j] used}
    template <class S> static pair<int, vector<pair<int, int>>> lcs(const S &s, const S &t) {
        const ll BIG = 1 << 20; // mismatches never chosen over delete + insert
        auto [cost, ops] = align(s, t, 1, 1, [&](const auto &x, const auto &y) -> ll {
            return x == y ? 0 : BIG;
        });
        vector<pair<int, int>> res;
        for (auto [i, j] : ops)
            if (i >= 0 && j >= 0 && s[i] == t[j]) res.push_back({i, j});
        (void)cost;
        return {(int)res.size(), res};
    }
};
