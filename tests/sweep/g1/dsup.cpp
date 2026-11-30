#include "pre.h"
#include "../../../01_Data_Structures/DSU_Persistent.cpp"
#include "post.h"
vector<int> relabel(vector<int> c, int u, int v) { int a = c[u], b = c[v]; for (auto &x : c) if (x == b) x = a; return c; }
signed main() {
    { DSU_Partially_Persistent d(0); }
    for (cs_ = 0; cs_ < 3000; cs_++) {
        int n = rnd(1, 8), q = rnd(0, 12);
        DSU_Partially_Persistent d(n);
        vector<vector<int>> hist; vector<int> c(n + 1); iota(c.begin(), c.end(), 0); hist.push_back(c);
        for (int i = 0; i < q; i++) {
            int u = rnd(1, n), v = rnd(1, n);
            int t = d.unite(u, v); CHECK(t == i + 1); CHECK(d.now == i + 1);
            c = relabel(c, u, v); hist.push_back(c);
        }
        for (int t = 0; t <= q + 1; t++) {
            auto &h = hist[min<int>(t, q)];
            for (int u = 1; u <= n; u++) {
                int sz = count(h.begin() + 1, h.end(), h[u]);
                CHECK(d.size(u, t) == sz);
                for (int v = 1; v <= n; v++) CHECK(d.same(u, v, t) == (h[u] == h[v]));
            }
        }
        // full
        DSU_Fully_Persistent f(n);
        vector<vector<int>> vs; iota(c.begin(), c.end(), 0); vs.push_back(c);
        for (int i = 0; i < q; i++) {
            int ver = rnd(0, (int)vs.size() - 1), u = rnd(1, n), v = rnd(1, n);
            int nv = f.unite(ver, u, v); CHECK(nv == (int)vs.size());
            vs.push_back(relabel(vs[ver], u, v));
        }
        for (int ver = 0; ver < (int)vs.size(); ver++) {
            auto &h = vs[ver]; set<int> comps(h.begin() + 1, h.end());
            CHECK(f.components(ver) == (int)comps.size());
            for (int u = 1; u <= n; u++) {
                CHECK(f.size(ver, u) == count(h.begin() + 1, h.end(), h[u]));
                CHECK(h[f.find(ver, u)] == h[u]);
                for (int v = 1; v <= n; v++) CHECK(f.same(ver, u, v) == (h[u] == h[v]));
            }
        }
    }
    puts("partial/full random OK");
}
