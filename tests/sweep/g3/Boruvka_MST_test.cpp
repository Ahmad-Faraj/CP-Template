#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Boruvka_MST.cpp"
mt19937 rng(6);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int f[20]; int fd(int x) { return f[x] == x ? x : f[x] = fd(f[x]); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(0, 8), m = n ? rnd(0, 16) : 0;
        bool big = rnd(0, 9) == 0;
        Boruvka_MST b(n);
        vector<array<int, 3>> E;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = big ? rnd(-1, 1) * (ll)1e15 + rnd(-2, 2) : rnd(-3, 3);
            b.add_edge(u, v, w), E.push_back({w, u, v});
        }
        bool implicit = rnd(0, 1);
        ll tot;
        if (implicit) tot = b.run([&](const vector<int> &comp) {
            vector<tuple<ll, int, int>> c; // all crossing edges (extra candidates are fine)
            for (auto [w, u, v] : E) if (comp[u] != comp[v]) c.push_back({w, u, v});
            shuffle(c.begin(), c.end(), rng);
            return c;
        });
        else tot = b.build();
        sort(E.begin(), E.end());
        iota(f, f + 20, 0);
        ll k = 0; int comps = n;
        for (auto [w, u, v] : E) if (fd(u) != fd(v)) f[fd(u)] = fd(v), k += w, comps--;
        assert(tot == k && b.total == k);
        assert(b.component_count() == comps && b.is_spanning() == (comps <= 1));
        assert((int)b.chosen.size() == n - comps);
        iota(f, f + 20, 0); ll s = 0;
        for (auto [w, u, v] : b.chosen) { assert(fd(u) != fd(v)); f[fd(u)] = fd(v); s += w; }
        assert(s == k);
        for (int v = 1; v <= n; v++) for (int u = 1; u <= n; u++)
            assert((fd(u) == fd(v)) == (b.comp_of(u) == b.comp_of(v)));
        cases++;
    }
    printf("ok %lld\n", cases);
}
