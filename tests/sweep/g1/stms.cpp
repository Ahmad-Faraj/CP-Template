#include "pre.h"
#include "../../../02_Range_Query/Segment_Tree_Max_Subarray.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 10); vector<ll> a(n); bool z = rnd(0, 4) == 0; ll R = cs_ % 10 == 0 ? 1000000000 : 5;
        if (!z) for (auto &x : a) x = rnd(-R, cs_ % 3 == 0 ? -1 : R);
        Segment_Tree_Max_Subarray st = z ? Segment_Tree_Max_Subarray(n) : Segment_Tree_Max_Subarray(a);
        for (int q = 0; q < 30; q++) {
            if (rnd(0, 2) == 0) { int i = rnd(0, n - 1); ll v = rnd(-R, R); st.set(i, v); a[i] = v; }
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            ll best = LLONG_MIN, pre = LLONG_MIN, suf = LLONG_MIN, sum = 0;
            for (int i = l; i <= r; i++) { sum += a[i]; pre = max(pre, sum); ll t = 0; for (int j = i; j <= r; j++) t += a[j], best = max(best, t); t = 0; for (int j = i; j <= r; j++) t += a[j]; suf = max(suf, t); }
            auto nd = st.query(l, r);
            CHECK(st.max_subarray(l, r) == best && st.max_prefix(l, r) == pre && st.max_suffix(l, r) == suf && st.sum(l, r) == sum);
            CHECK(nd.best == best && nd.sum == sum);
        }
    }
    puts("OK");
}
