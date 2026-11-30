#include "pre.h"
#include "../../../02_Range_Query/Fenwick_Tree_Range.cpp"
#include "post.h"
signed main() {
    { Fenwick_Tree_Range e(0); CHECK(e.sum(1, 0) == 0); Fenwick_Tree_Range e2; }
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9); vector<ll> a(n + 1); for (int i = 1; i <= n; i++) a[i] = rnd(-3, 3);
        Fenwick_Tree_Range b = rnd(0, 1) ? Fenwick_Tree_Range(vector<ll>(a.begin() + 1, a.end())) : (a.assign(n + 1, 0), Fenwick_Tree_Range(n));
        ll BIG = cs_ % 9 == 0 ? 100000000000000LL : 3;
        for (int q = 0; q < 30; q++) {
            int l = rnd(1, n), r = rnd(1, n); if (rnd(0, 6) && l > r) swap(l, r); ll x = rnd(-BIG, BIG); int op = rnd(0, 5);
            if (op == 0) { b.add(l, r, x); for (int i = l; i <= r; i++) a[i] += x; }
            else if (op == 1) { b.add(l, x); a[l] += x; }
            else if (op == 2) { b.set(l, x); a[l] = x; }
            else if (op == 3) CHECK(b.get(l) == a[l]);
            ll s = 0; for (int i = l; i <= r; i++) s += a[i]; CHECK(b.sum(l, r) == s);
            ll p = 0; for (int i = 1; i <= l; i++) p += a[i]; CHECK(b.prefix(l) == p); CHECK(b.prefix(0) == 0);
        }
        int N = rnd(1, 5), M = rnd(1, 5); Fenwick_Tree_2D g(N, M); Fenwick_Tree_2D_Range h(N, M);
        vector<vector<ll>> G(N + 1, vector<ll>(M + 1)), H = G;
        for (int q = 0; q < 30; q++) {
            int x1 = rnd(1, N), x2 = rnd(1, N), y1 = rnd(1, M), y2 = rnd(1, M); if (rnd(0, 6)) { if (x1 > x2) swap(x1, x2); if (y1 > y2) swap(y1, y2); }
            ll v = rnd(-3, 3); int op = rnd(0, 3);
            if (op == 0) { g.add(x1, y1, v); G[x1][y1] += v; }
            else if (op == 1) { g.set(x1, y1, v); G[x1][y1] = v; }
            else if (op == 2) { h.add(x1, y1, x2, y2, v); for (int i = x1; i <= x2; i++) for (int j = y1; j <= y2; j++) H[i][j] += v; }
            CHECK(g.get(x1, y1) == G[x1][y1]);
            ll s1 = 0, s2 = 0; for (int i = x1; i <= x2; i++) for (int j = y1; j <= y2; j++) s1 += G[i][j], s2 += H[i][j];
            CHECK(g.sum(x1, y1, x2, y2) == s1); CHECK(h.sum(x1, y1, x2, y2) == s2);
        }
    }
    puts("OK");
}
