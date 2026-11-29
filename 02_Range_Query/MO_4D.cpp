// MO 4D: offline queries on TWO ranges at once - Mo's algorithm with four moving pointers.
// Use when: answer depends on pairs (i in [l1, r1], j in [l2, r2]): "count pairs with
//           a[i] == a[j]", "most frequent value in subtree(u) + subtree(v)" (Euler tour ranges,
//           CF 1767F), and a one-element add / remove of either range is O(1).
// Usage: MO_4D mo(n);  mo.add_query(l1, r1, l2, r2);   // per query, in input order
//        vector<ll> ans = mo.run(
//            [&](int i, int side) { ... },   // add element i to range side (0 or 1)
//            [&](int i, int side) { ... },   // remove element i from range side
//            [&]() -> ll { return cur; });   // current answer
// Handles: empty ranges (r < l), overlapping or identical ranges, answers in input order.
// Time: O(n * q^(3/4)) hook calls with the default B = n / q^(1/4) (n = q = 1e5: ~6e8 worst);
//       set mo.B before run() to tune
// Indexing: 0-based positions in [0, n), ranges inclusive
// Note: the two ranges share nothing inside MO_4D; if elements are counted in a shared table,
//       an index present in both ranges is added twice (once per side) - design hooks for that.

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
