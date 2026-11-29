// MO Rollback: Mo's algorithm that only ever ADDS and then rolls back (no remove), for windows
// whose statistic cannot be undone element by element (max, DSU components, mex of insertions).
// Use when: offline "[l, r]" queries where add is easy but remove is hard: max distance between
//           equal values in a range, components using edges l..r (DSU with rollback), "max of
//           cnt[x] * x" (JOI Historical Research), longest consecutive run of values.
// Usage: MO_Rollback mo(n);           // positions 0..n-1 (array cells or edge indices)
//        mo.add_query(l, r);
//        vector<ll> ans = mo.run(
//            [&](int i) { /* add position i, pushing undo info on your stack */ },
//            [&]() -> int { return /* snapshot, e.g. stk.size() */; },
//            [&](int s) { /* undo until snapshot s */ },
//            [&]() -> ll { return /* current answer */; });
// Handles: queries inside one block (brute force), l == r, n = 1, any query order.
// Time: O(n sqrt(q) + q * n / sqrt(q)) add calls, i.e. O(n sqrt q) total; rollback O(undone)
// Indexing: 0-based inclusive [l, r]; ans[i] = answer to the i-th add_query
// Note: your structure must start empty; run() rolls back to its first snapshot per block.
//       Pair with DSU_Rollback.cpp for connectivity (no path compression there).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct MO_Rollback {
    struct Query { int l, r, idx; };
    int n;
    vector<Query> qs;

    MO_Rollback(int n) : n(n) {}

    void add_query(int l, int r) { qs.push_back({l, r, (int)(qs.size())}); }

    template <typename Add, typename Snap, typename Roll, typename Get>
    vector<ll> run(Add add, Snap snapshot, Roll rollback, Get get) {
        vector<ll> ans(qs.size());
        if (qs.empty()) return ans;
        int B = max<int>(1, (int)(n / sqrt(double(qs.size()))));
        sort(qs.begin(), qs.end(), [&](const Query &x, const Query &y) {
            return x.l / B != y.l / B ? x.l / B < y.l / B : x.r < y.r;
        });
        int base = snapshot();
        for (size_t i = 0; i < qs.size();) {
            int blk = qs[i].l / B, R = min(n - 1, (blk + 1) * B - 1); // last index of the block
            rollback(base);
            int cr = R; // positions (R, cr] are in the structure
            for (; i < qs.size() && qs[i].l / B == blk; i++) {
                auto &q = qs[i];
                if (q.r <= R) { // short query: brute force inside the block
                    int s = snapshot();
                    for (int j = q.l; j <= q.r; j++) add(j);
                    ans[q.idx] = get();
                    rollback(s);
                    continue;
                }
                while (cr < q.r) add(++cr);
                int s = snapshot();
                for (int j = R; j >= q.l; j--) add(j);
                ans[q.idx] = get();
                rollback(s);
            }
        }
        rollback(base);
        return ans;
    }
};
