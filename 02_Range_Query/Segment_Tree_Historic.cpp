// What: range add array that also gives hist_sum (a[i] summed over all tick() moments) and
//       hist_max (the largest value a[i] ever had).
// Use when:
//   - sum of f(x..y) over ALL subarrays inside [l, r] (offline): sweep y, keep a[x] = f(x..y)
//     with range adds, tick() after each y; at y = r answer hist_sum(l, r)
//   - "largest value position i ever had" under range adds
// Note: 1-based. hist_sum grows like ticks * value: watch overflow.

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

    // a[l..r] += x
    void add(int l, int r, ll x) { if (l <= r) upd(1, 1, n, l, r, Tag{x, 0, 0, x > 0 ? x : 0}); }
    // hist[i] += a[i], i in [l, r]
    void tick(int l, int r) { if (l <= r) upd(1, 1, n, l, r, Tag{0, 1, 0, 0}); }
    void tick() { tick(1, n); } // hist[i] += a[i] for all i
    ll sum(int l, int r) { return l > r ? 0 : qs(1, 1, n, l, r, 0); } // returns sum a[l..r]
    ll hist_sum(int l, int r) { return l > r ? 0 : qs(1, 1, n, l, r, 1); } // returns sum hist[l..r]
    ll max(int l, int r) { return l > r ? NEG : qm(1, 1, n, l, r, 0); } // returns max a[l..r]
    // returns max value ever in [l, r]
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
