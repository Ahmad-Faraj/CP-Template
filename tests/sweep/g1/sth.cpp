#include "pre.h"
#include "../../../02_Range_Query/Segment_Tree_Historic.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9); vector<ll> a(n + 1, 0), h(n + 1, 0), hm(n + 1); bool fa = rnd(0, 1); if (fa) for (int i = 1; i <= n; i++) a[i] = rnd(-5, 5);
        for (int i = 1; i <= n; i++) hm[i] = a[i];
        Segment_Tree_Historic st = fa ? Segment_Tree_Historic(vector<ll>(a.begin() + 1, a.end())) : Segment_Tree_Historic(n);
        for (int q = 0; q < 40; q++) {
            int l = rnd(1, n), r = rnd(1, n); if (rnd(0, 6) && l > r) swap(l, r); int op = rnd(0, 3); ll x = rnd(-4, 4);
            if (op == 0) { st.add(l, r, x); for (int i = l; i <= r; i++) a[i] += x, hm[i] = max(hm[i], a[i]); }
            else if (op == 1) { st.tick(l, r); for (int i = l; i <= r; i++) h[i] += a[i]; }
            else if (op == 2) { st.tick(); for (int i = 1; i <= n; i++) h[i] += a[i]; }
            ll s = 0, hs = 0, mx = Segment_Tree_Historic::NEG, hmx = Segment_Tree_Historic::NEG;
            for (int i = l; i <= r; i++) s += a[i], hs += h[i], mx = max(mx, a[i]), hmx = max(hmx, hm[i]);
            CHECK(st.sum(l, r) == s); CHECK(st.hist_sum(l, r) == hs); CHECK(st.max(l, r) == mx); CHECK(st.hist_max(l, r) == hmx);
        }
    }
    puts("OK");
}
