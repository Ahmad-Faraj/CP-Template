// Use when: offline queries on pairs i in [l1, r1], j in [l2, r2]: "count pairs a[i] == a[j]",
//           "most frequent value in subtree(u) + subtree(v)" (CF 1767F).
// Usage: MO_4D mo(n); mo.add_query(l1, r1, l2, r2);
//        mo.run(add(i, side), remove(i, side), answer())  · 0-based [l, r]
// Time: O(n * q^(3/4)) add / remove calls (~6e8 at n = q = 1e5)
// Note: an index in both ranges is added twice (once per side).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct MO_4D {
    struct Query {
        int l1, r1, l2, r2, idx;
    };
    int n, B = 0;
    vector<Query> qs;

    MO_4D(int n) : n(n) {}

    void add_query(int l1, int r1, int l2, int r2) {
        qs.push_back({l1, r1, l2, r2, (int)qs.size()});
    }

    template <class Add, class Rem, class Get> vector<ll> run(Add add, Rem rem, Get get) {
        int q = (int)qs.size();
        vector<ll> ans(q);
        if (!q) return ans;
        if (!B) B = max<int>(1, (int)(n / pow((double)q, 0.25)));
        sort(qs.begin(), qs.end(), [&](const Query &a, const Query &b) {
            array<int, 4> x{a.l1 / B, a.r1 / B, a.l2 / B, a.r2};
            array<int, 4> y{b.l1 / B, b.r1 / B, b.l2 / B, b.r2};
            return x < y;
        });
        int L[2] = {0, 0}, R[2] = {-1, -1};
        for (auto &qu : qs) {
            int tl[2] = {qu.l1, qu.l2}, tr[2] = {qu.r1, qu.r2};
            for (int s = 0; s < 2; s++) {
                if (tl[s] > tr[s]) tl[s] = L[s], tr[s] = L[s] - 1; // empty: shrink in place
                while (R[s] < tr[s]) add(++R[s], s);
                while (L[s] > tl[s]) add(--L[s], s);
                while (R[s] > tr[s]) rem(R[s]--, s);
                while (L[s] < tl[s]) rem(L[s]++, s);
            }
            ans[qu.idx] = get();
        }
        return ans;
    }
};
