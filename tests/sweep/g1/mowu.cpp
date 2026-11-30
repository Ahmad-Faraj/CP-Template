#include "pre.h"
#include "../../../02_Range_Query/MO_With_Updates.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 10); vector<ll> a(n); for (auto &x : a) x = rnd(-2, 2);
        MO_With_Updates mo(a); vector<ll> exp, b = a; int ops = rnd(0, 20); bool noup = rnd(0, 3) == 0;
        for (int i = 0; i < ops; i++) {
            if (!noup && rnd(0, 1)) { int p = rnd(0, n - 1); ll v = rnd(-2, 2); mo.add_update(p, v); b[p] = v; }
            else { int l = rnd(0, n - 1), r = rnd(l, n - 1); mo.add_query(l, r); ll s = 0; map<ll, int> c; for (int j = l; j <= r; j++) c[b[j]]++; for (auto [k, v] : c) s += v * v; exp.push_back(s); }
        }
        map<ll, ll> cnt; ll cur = 0;
        auto ans = mo.run([&](ll x) { cur += 2 * cnt[x] + 1; cnt[x]++; }, [&](ll x) { CHECK(cnt[x] > 0); cnt[x]--; cur -= 2 * cnt[x] + 1; }, [&]() -> ll { return cur; });
        CHECK(ans == exp);
    }
    puts("OK");
}
