#include "pre.h"
#include "../../../01_Data_Structures/Dynamic_Diameter.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9), shape = rnd(0, 3); ll W = cs_ % 5 == 0 ? 1000000000000LL : 5;
        vector<array<ll, 3>> e;
        for (int i = 1; i < n; i++) { int p = shape == 0 ? i - 1 : shape == 1 ? 0 : rnd(0, i - 1);
            if (rnd(0, 1)) e.push_back({p, i, rnd(0, W)}); else e.push_back({i, p, rnd(0, W)}); }
        shuffle(e.begin(), e.end(), rng_);
        // relabel vertices randomly
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng_);
        for (auto &x : e) x[0] = perm[x[0]], x[1] = perm[x[1]];
        Dynamic_Diameter dd(n, e);
        auto brute = [&]() { ll best = 0;
            vector<vector<pair<int, ll>>> g(n); for (auto &x : e) g[x[0]].push_back({x[1], x[2]}), g[x[1]].push_back({x[0], x[2]});
            for (int s = 0; s < n; s++) { vector<ll> d(n, -1); d[s] = 0; vector<int> st{(int)s};
                while (!st.empty()) { int u = st.back(); st.pop_back(); for (auto [v, w] : g[u]) if (d[v] < 0) d[v] = d[u] + w, st.push_back(v); }
                for (auto x : d) best = max(best, x); }
            return best; };
        CHECK(dd.diameter() == brute());
        int q = rnd(0, 10);
        for (int i = 0; i < q && n > 1; i++) { int id = rnd(0, n - 2); ll w = rnd(0, W);
            dd.set_weight(id, w); e[id][2] = w; CHECK(dd.weight[id] == w); CHECK(dd.diameter() == brute()); }
    }
    puts("OK");
}
