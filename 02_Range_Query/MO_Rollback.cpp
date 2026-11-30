// Use when: offline "[l, r]" queries where add is easy but remove is hard: max distance between
//           equal values, components of edges l..r, "max cnt[x] * x" (JOI Historical Research).
// Usage: MO_Rollback mo(n); mo.add_query(l, r);
//        mo.run(add(i), snapshot() -> int, undo_to(s), answer())  · 0-based [l, r]
// Time: O(n sqrt q) adds · Note: your structure must start empty.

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
