#include "pre.h"
#include "../../../02_Range_Query/MO_4D.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9), q = rnd(0, 12); vector<ll> a(n); for (auto &x : a) x = rnd(0, 2);
        MO_4D mo(n); if (cs_ % 3 == 0) mo.B = rnd(1, 4); vector<ll> exp;
        for (int i = 0; i < q; i++) { int l1 = rnd(0, n - 1), r1 = rnd(0, n - 1), l2 = rnd(0, n - 1), r2 = rnd(0, n - 1);
            if (rnd(0, 4)) { if (l1 > r1) swap(l1, r1); if (l2 > r2) swap(l2, r2); }
            mo.add_query(l1, r1, l2, r2); ll c = 0; for (int x = l1; x <= r1; x++) for (int y = l2; y <= r2; y++) c += a[x] == a[y]; exp.push_back(c); }
        ll cnt[2][3] = {}; ll cur = 0; vector<int> in[2] = {vector<int>(n), vector<int>(n)};
        auto ans = mo.run([&](int i, int s) { CHECK(i >= 0 && i < n && !in[s][i]); in[s][i] = 1; cur += cnt[s ^ 1][a[i]]; cnt[s][a[i]]++; },
                          [&](int i, int s) { CHECK(in[s][i]); in[s][i] = 0; cnt[s][a[i]]--; cur -= cnt[s ^ 1][a[i]]; },
                          [&]() -> ll { return cur; });
        CHECK(ans == exp);
    }
    puts("OK");
}
