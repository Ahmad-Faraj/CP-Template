// Use when: offline "set a[p] = v" mixed with "f(a[l..r])", f with O(1) add / remove (CF 940F).
// Usage: MO_With_Updates mo(a); mo.add_update(p, v); mo.add_query(l, r);
//        mo.run(add(value), remove(value), answer())  · 0-based [l, r]
// Time: O(n^(5/3)) · Note: callbacks get VALUES, not positions. run() once.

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
