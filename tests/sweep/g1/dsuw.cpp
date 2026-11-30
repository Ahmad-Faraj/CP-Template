#include "pre.h"
#include "../../../01_Data_Structures/DSU_Weighted.cpp"
#include "post.h"
template <int Base, ll Mod> void test(ll wlo, ll whi) {
    auto nrm = [](ll x) { return Mod > 0 ? ((x % Mod) + Mod) % Mod : x; };
    auto comb = [&](ll a, ll b) { return Mod < 0 ? (a ^ b) : nrm(a + b); };
    auto sub = [&](ll a, ll b) { return Mod < 0 ? (a ^ b) : nrm(a - b); };
    for (int it = 0; it < 3000; it++, cs_++) {
        int n = rnd(1, 8), q = rnd(0, 15);
        DSU_Weighted<ll, Base, Mod> d(n);
        vector<vector<pair<int, ll>>> g(n + Base);
        auto pots = [&](int s) { // potential relative to s, LLONG_MIN = unreachable
            vector<ll> p(n + Base, LLONG_MIN); p[s] = 0; queue<int> qq; qq.push(s);
            while (!qq.empty()) { int x = qq.front(); qq.pop();
                for (auto [y, w] : g[x]) if (p[y] == LLONG_MIN) p[y] = comb(p[x], w), qq.push(y); }
            return p; };
        int comps = n;
        for (int i = 0; i < q; i++) {
            int u = rnd(Base, n - 1 + Base), v = rnd(Base, n - 1 + Base); ll w = rnd(wlo, whi);
            auto p = pots(u);
            bool expect = p[v] == LLONG_MIN ? true : sub(p[v], p[u]) == nrm(w);
            if (Mod < 0 && p[v] != LLONG_MIN) expect = (p[v] == w);
            bool got = d.unite(u, v, w);
            CHECK(got == expect);
            if (got) { if (p[v] == LLONG_MIN) comps--; ll ww = Mod < 0 ? w : nrm(w);
                g[u].push_back({v, ww}); g[v].push_back({u, Mod < 0 ? ww : nrm(-ww)}); }
            CHECK(d.components == comps);
            for (int a = Base; a < n + Base; a++) { auto pa = pots(a);
                int sz = 0; for (int b = Base; b < n + Base; b++) sz += pa[b] != LLONG_MIN;
                CHECK(d.size(a) == sz);
                for (int b = Base; b < n + Base; b++) {
                    CHECK(d.same(a, b) == (pa[b] != LLONG_MIN));
                    if (pa[b] != LLONG_MIN) CHECK(d.diff(a, b) == (Mod < 0 ? pa[b] : sub(pa[b], 0)));
                } }
        }
    }
}
signed main() {
    test<1, 0>(-3, 3); test<0, 0>(-3, 3); test<1, 2>(-2, 3); test<1, 5>(-7, 7); test<1, 1>(-3, 3);
    test<1, -1>(0, 7); test<0, -1>(0, 3);
    test<1, 0>(-1000000000000000LL, 1000000000000000LL);
    { DSU_Parity p(0); DSU_Xor x(1); CHECK(x.unite(1, 1, 0)); CHECK(!x.unite(1, 1, 3)); }
    puts("OK");
}
