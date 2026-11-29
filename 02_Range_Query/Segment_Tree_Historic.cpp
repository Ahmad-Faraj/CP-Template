// Segment Tree Historic: range add, plus "history" queries: the sum over time of every a[i]
//                        (historic sum) and the largest value a[i] ever had (historic max).
// Use when: "after each operation add a[i] to b[i]" then "sum of b[l..r]"; "the maximum value
//           a[i] has ever reached", "highest point ever on [l, r]"; offline "sum over all
//           subarrays [x, y] inside [l, r] of f(x, y)" by sweeping y and calling tick().
// Usage: Segment_Tree_Historic st(n);  or st(a) (a 0-based -> positions 1..n)
//        st.add(l, r, x);              // a[i] += x on [l, r]
//        st.tick(); st.tick(l, r);     // hist[i] += a[i] on all / on [l, r] (one time step)
//        st.sum(l, r); st.max(l, r);   // current values
//        st.hist_sum(l, r);            // sum of hist[i];  hist starts at 0
//        st.hist_max(l, r);            // max over i in [l, r] of the largest a[i] ever seen
// Handles: negative adds, ticks on sub-ranges, l > r (sum 0, max -INF, updates no-op).
// Time: build O(n) | every operation O(log n)
// Indexing: 1-based inclusive [l, r]
// Note: hist_max counts the starting values too. hist_sum grows like (ticks * value): watch ll
//       overflow (ticks <= 2e5, |a| <= 1e9 fits). For historic MIN negate everything.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Segment_Tree_Historic {
    static constexpr ll NEG = LLONG_MIN / 4;
    struct Tag {
        ll A = 0;  // total add
        ll T = 0;  // ticks
        ll C = 0;  // sum over ticks of the add pending at that tick
        ll HA = 0; // max prefix of adds (0 = the empty prefix)
    };
    int n;
    vector<ll> s, hs, mx, hmx, len;
    vector<Tag> tg;

    Segment_Tree_Historic(int n)
        : n(n), s(4 * n + 4), hs(4 * n + 4), mx(4 * n + 4), hmx(4 * n + 4), len(4 * n + 4),
          tg(4 * n + 4) {
        if (n) build(1, 1, n, nullptr);
    }
    Segment_Tree_Historic(const vector<ll> &a) : Segment_Tree_Historic(0) {
        n = (int)a.size();
        s.assign(4 * n + 4, 0), hs = mx = hmx = len = s, tg.assign(4 * n + 4, Tag());
        if (n) build(1, 1, n, &a);
    }

    void add(int l, int r, ll x) { if (l <= r) upd(1, 1, n, l, r, Tag{x, 0, 0, x > 0 ? x : 0}); }
    void tick(int l, int r) { if (l <= r) upd(1, 1, n, l, r, Tag{0, 1, 0, 0}); }
    void tick() { tick(1, n); }
    ll sum(int l, int r) { return l > r ? 0 : qs(1, 1, n, l, r, 0); }
    ll hist_sum(int l, int r) { return l > r ? 0 : qs(1, 1, n, l, r, 1); }
    ll max(int l, int r) { return l > r ? NEG : qm(1, 1, n, l, r, 0); }
    ll hist_max(int l, int r) { return l > r ? NEG : qm(1, 1, n, l, r, 1); }

  private:
    void pull(int x) {
        s[x] = s[2 * x] + s[2 * x + 1], hs[x] = hs[2 * x] + hs[2 * x + 1];
        mx[x] = std::max(mx[2 * x], mx[2 * x + 1]), hmx[x] = std::max(hmx[2 * x], hmx[2 * x + 1]);
    }
    void build(int x, int b, int e, const vector<ll> *a) {
        len[x] = e - b + 1;
        if (b == e) {
            s[x] = mx[x] = hmx[x] = a ? (*a)[b - 1] : 0;
            return;
        }
        int m = (b + e) / 2;
        build(2 * x, b, m, a), build(2 * x + 1, m + 1, e, a);
        pull(x);
    }
    void apply(int x, const Tag &g) { // g happens after the tag already stored at x
        hs[x] += g.T * s[x] + g.C * len[x];
        s[x] += g.A * len[x];
        hmx[x] = std::max(hmx[x], mx[x] + g.HA);
        mx[x] += g.A;
        Tag &f = tg[x];
        f.C += g.C + g.T * f.A;
        f.HA = std::max(f.HA, f.A + g.HA);
        f.T += g.T, f.A += g.A;
    }
    void push(int x) {
        Tag &f = tg[x];
        if (f.A || f.T || f.C || f.HA) {
            apply(2 * x, f), apply(2 * x + 1, f);
            f = Tag();
        }
    }
    void upd(int x, int b, int e, int l, int r, const Tag &g) {
        if (r < b || e < l) return;
        if (l <= b && e <= r) { apply(x, g); return; }
        push(x);
        int m = (b + e) / 2;
        upd(2 * x, b, m, l, r, g), upd(2 * x + 1, m + 1, e, l, r, g);
        pull(x);
    }
    ll qs(int x, int b, int e, int l, int r, int h) {
        if (r < b || e < l) return 0;
        if (l <= b && e <= r) return h ? hs[x] : s[x];
        push(x);
        int m = (b + e) / 2;
        return qs(2 * x, b, m, l, r, h) + qs(2 * x + 1, m + 1, e, l, r, h);
    }
    ll qm(int x, int b, int e, int l, int r, int h) {
        if (r < b || e < l) return NEG;
        if (l <= b && e <= r) return h ? hmx[x] : mx[x];
        push(x);
        int m = (b + e) / 2;
        return std::max(qm(2 * x, b, m, l, r, h), qm(2 * x + 1, m + 1, e, l, r, h));
    }
};
