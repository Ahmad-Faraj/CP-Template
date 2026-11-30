#include "pre.h"
#include "../../../02_Range_Query/Range_Mode.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, cs_ < 3000 ? 12 : 60); ll V = rnd(0, 4); vector<ll> a(n); for (auto &x : a) x = rnd(-V, V);
        if (cs_ % 13 == 0) for (auto &x : a) x = 7;
        Range_Mode rm(a);
        for (int l = 1; l <= n; l++) for (int r = l; r <= n; r++) { map<ll, int> c; for (int i = l - 1; i < r; i++) c[a[i]]++;
            ll bv = 0; int bf = 0; for (auto [v, f] : c) if (f > bf) bv = v, bf = f;
            auto [v, f] = rm.query(l, r); CHECK(v == bv && f == bf); }
    }
    puts("OK");
}
