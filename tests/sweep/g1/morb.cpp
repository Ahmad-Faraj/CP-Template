#include "pre.h"
#include "../../../02_Range_Query/MO_Rollback.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 10), q = rnd(0, 15); vector<ll> a(n); for (auto &x : a) x = rnd(0, 3);
        MO_Rollback mo(n); vector<ll> exp;
        for (int i = 0; i < q; i++) { int l = rnd(0, n - 1), r = rnd(l, n - 1); mo.add_query(l, r);
            // max distance between equal values
            ll best = 0; for (int x = l; x <= r; x++) for (int y = x; y <= r; y++) if (a[x] == a[y]) best = max<ll>(best, y - x); exp.push_back(best); }
        // structure: first/last occurrence per value, with undo stack
        vector<int> fst(4, -1), lst(4, -1); ll cur = 0; vector<array<ll, 4>> stk; vector<int> in(n, 0);
        auto ans = mo.run([&](int i) { CHECK(!in[i]); in[i] = 1; stk.push_back({a[i], fst[a[i]], lst[a[i]], cur}); int v = a[i];
                if (fst[v] < 0) fst[v] = lst[v] = i; else fst[v] = min<int>(fst[v], i), lst[v] = max<int>(lst[v], i); cur = max<ll>(cur, lst[v] - fst[v]); },
            [&]() -> int { return stk.size(); },
            [&](int s) { while ((int)stk.size() > s) { auto [v, f, l, c] = stk.back(); stk.pop_back(); int pos = -1;
                // find which index was added: we need it to clear in[], recompute from f/l change
                (void)pos; fst[v] = f, lst[v] = l, cur = c; } fill(in.begin(), in.end(), 0); for (int v = 0; v < 4; v++) if (fst[v] >= 0) for (int j = fst[v]; j <= lst[v]; j++) if (a[j] == v) in[j] = 1; },
            [&]() -> ll { return cur; });
        CHECK(ans == exp); CHECK(stk.empty());
    }
    puts("OK");
}
