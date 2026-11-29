// MO With Updates: Mo's algorithm with a time axis, for offline range queries mixed with point
// assignments ("a[p] = v").
// Use when: "q operations: set a[p] = v, or ask f(a[l..r])" where f has O(1) add/remove but no
//           merge: distinct count, mex-like counts, sum of cnt^2, "count values seen exactly k
//           times" with updates (CF 940F, Coach Academy Mo with updates).
// Usage: MO_With_Updates mo(a);               // a = initial values, 0-based
//        mo.add_update(p, v);                  // a[p] = v, in input order
//        mo.add_query(l, r);                   // sees every update added before it
//        vector<ll> ans = mo.run(
//            [&](ll x) { /* add value x to the window */ },
//            [&](ll x) { /* remove value x from the window */ },
//            [&]() -> ll { return /* current answer */; });
// Handles: queries before any update, no updates at all (degrades to plain Mo), l == r.
// Time: O(n^(5/3)) add/remove calls for n ~ q (block n^(2/3))
// Indexing: 0-based positions, inclusive [l, r]; ans[i] = answer to the i-th add_query
// Note: callbacks get VALUES (compress them first if you index cnt[] by value). run() once.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct MO_With_Updates {
    struct Query { int l, r, t, idx; };
    vector<ll> a;
    vector<pair<int, ll>> ups; // (position, value)
    vector<Query> qs;

    MO_With_Updates(const vector<ll> &a) : a(a) {}

    void add_update(int p, ll v) { ups.push_back({p, v}); }
    void add_query(int l, int r) { qs.push_back({l, r, (int)(ups.size()), (int)(qs.size())}); }

    template <typename Add, typename Remove, typename Get>
    vector<ll> run(Add add, Remove remove, Get get) {
        int n = (int)(a.size());
        vector<ll> ans(qs.size());
        int B = ups.empty() ? max<int>(1, (int)(sqrt(double(n))))
                            : max<int>(1, (int)(cbrt(double(n) * n)));
        sort(qs.begin(), qs.end(), [&](const Query &x, const Query &y) {
            if (x.l / B != y.l / B) return x.l / B < y.l / B;
            if (x.r / B != y.r / B) return x.r / B < y.r / B;
            return x.t < y.t;
        });
        vector<ll> b = a;
        int l = 0, r = -1, t = 0;
        auto toggle = [&](int k) { // apply update k, or undo it if it is already applied
            auto &[p, v] = ups[k];
            if (l <= p && p <= r) remove(b[p]), swap(b[p], v), add(b[p]);
            else swap(b[p], v);
        };
        for (auto &q : qs) {
            while (r < q.r) add(b[++r]);
            while (l > q.l) add(b[--l]);
            while (r > q.r) remove(b[r--]);
            while (l < q.l) remove(b[l++]);
            while (t < q.t) toggle(t++);
            while (t > q.t) toggle(--t);
            ans[q.idx] = get();
        }
        return ans;
    }
};
