#include "pre.h"
#include "../../../02_Range_Query/Sqrt_Tree.cpp"
#include "post.h"
const ll P = 1000000007;
struct M { ll a = 1, b = 0; }; // x -> a x + b, op(f, g) = g after f... use composition as matrix product order-sensitive
signed main() {
    auto op = [](M f, M g) { return M{f.a * g.a % P, (f.b * g.a + g.b) % P}; }; // apply f then g
    auto eq = [](M x, M y) { return x.a == y.a && x.b == y.b; };
    for (cs_ = 0; cs_ < 3000; cs_++) {
        int n = cs_ < 2000 ? rnd(1, 20) : rnd(1, 300); vector<M> a(n); for (auto &x : a) x = {rnd(0, 3), rnd(0, 3)};
        Sqrt_Tree<M, decltype(op)> st(a, op);
        auto sop = [](ll x, ll y) { return x + y; }; vector<ll> b(n); for (auto &x : b) x = rnd(-5, 5); Sqrt_Tree<ll, decltype(sop)> s2(b, sop);
        for (int q = 0; q < 60; q++) {
            if (rnd(0, 3) == 0) { int i = rnd(0, n - 1); M v{rnd(0, 3), rnd(0, 3)}; st.update(i, v); a[i] = v; ll w = rnd(-5, 5); s2.update(i, w); b[i] = w; }
            int l = rnd(0, n - 1), r = rnd(l, n - 1); M e = a[l]; ll s = b[l]; for (int i = l + 1; i <= r; i++) e = op(e, a[i]), s += b[i];
            CHECK(eq(st.query(l, r), e)); CHECK(s2.query(l, r) == s);
        }
        if (n <= 20) for (int l = 0; l < n; l++) { M e = a[l]; for (int r = l; r < n; r++) { if (r > l) e = op(e, a[r]); CHECK(eq(st.query(l, r), e)); } }
    }
    puts("OK");
}
