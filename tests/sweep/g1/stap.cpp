#include "pre.h"
#include "../../../02_Range_Query/Segment_Tree_AP.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 10); vector<ll> a(n + 1, 0); bool fromA = rnd(0, 1); if (fromA) for (int i = 1; i <= n; i++) a[i] = rnd(-5, 5);
        Segment_Tree_AP st = fromA ? Segment_Tree_AP(vector<ll>(a.begin() + 1, a.end())) : Segment_Tree_AP(n);
        for (int q = 0; q < 30; q++) {
            int l = rnd(1, n), r = rnd(1, n); if (rnd(0, 6) && l > r) swap(l, r); ll A = rnd(-5, 5), D = rnd(-5, 5); int op = rnd(0, 2);
            if (op == 0) { st.add(l, r, A, D); for (int i = l; i <= r; i++) a[i] += A + (i - l) * D; }
            else if (op == 1) { st.add(l, r, A); for (int i = l; i <= r; i++) a[i] += A; }
            ll s = 0; for (int i = l; i <= r; i++) s += a[i]; CHECK(st.sum(l, r) == s); CHECK(st.get(l) == a[l]);
        }
    }
    puts("OK");
}
