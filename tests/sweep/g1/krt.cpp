#include "pre.h"
#include "../../../01_Data_Structures/Kruskal_Reconstruction_Tree.cpp"
#include "post.h"
signed main() {
    { Kruskal_Reconstruction_Tree k(0, {}); CHECK(k.roots.empty()); }
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 8), m = rnd(0, 12); ll lo = cs_ % 3 == 0 ? -5 : 0;
        vector<array<ll, 3>> e; for (int i = 0; i < m; i++) e.push_back({rnd(lo, 5), rnd(1, n), rnd(1, n)});
        Kruskal_Reconstruction_Tree k(n, e);
        auto reach = [&](int u, ll w) { vector<int> seen(n + 1); seen[u] = 1; bool ch = true;
            while (ch) { ch = false; for (auto &x : e) if (x[0] <= w && (seen[x[1]] ^ seen[x[2]])) seen[x[1]] = seen[x[2]] = 1, ch = true; }
            return seen; };
        auto full = [&](int u) { return reach(u, LLONG_MAX); };
        set<vector<int>> comps; for (int u = 1; u <= n; u++) comps.insert(full(u));
        CHECK(k.roots.size() == comps.size());
        vector<int> lf = k.leaf_order; sort(lf.begin(), lf.end()); vector<int> idn(n); iota(idn.begin(), idn.end(), 1); CHECK(lf == idn);
        for (int u = 1; u <= n; u++) {
            CHECK(k.leaf_order[k.lo[u]] == u);
            for (ll w = lo - 1; w <= 6; w++) {
                auto s = reach(u, w); int x = k.component(u, w);
                vector<int> vs = k.vertices(x); vector<int> exp; for (int v = 1; v <= n; v++) if (s[v]) exp.push_back(v);
                sort(vs.begin(), vs.end()); CHECK(vs == exp); CHECK(k.component_size(u, w) == (int)exp.size());
                if (x > n) CHECK(k.val[x] <= w);
            }
            auto f = full(u);
            for (int v = 1; v <= n; v++) {
                CHECK(k.connected(u, v) == (bool)f[v]);
                ll exp = LLONG_MAX; if (u == v) exp = 0; else if (f[v]) { for (ll w = lo - 1; w <= 6; w++) if (reach(u, w)[v]) { exp = w; break; } }
                // u == v: header says 0
                CHECK(k.max_edge(u, v) == exp);
                if (f[v]) { int a = k.lca(u, v); CHECK(k.is_anc(a, u) && k.is_anc(a, v)); CHECK(k.val[a] == exp); }
            }
        }
    }
    puts("OK");
}
