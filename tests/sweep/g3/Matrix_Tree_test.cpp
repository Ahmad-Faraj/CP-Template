#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Matrix_Tree.cpp"
mt19937 rng(15);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    const ll mods[] = {2, 3, 7, 1000000007LL, 998244353LL};
    for (int it = 0; it < 6000; it++) {
        int n = rnd(1, 5), m = rnd(0, 8);
        ll mod = mods[rnd(0, 4)];
        Matrix_Tree mt(n);
        vector<array<ll, 3>> U, D;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n); ll w = rnd(0, 3) ? rnd(0, 3) : (ll)1e18 - rnd(0, 5);
            if (rnd(0, 1)) mt.add_edge(u, v, w), U.push_back({u, v, w}); else if (rnd(0,1)) mt.add_arc(u, v, w), D.push_back({u, v, w}); else mt.add_arc(u, v), D.push_back({u, v, 1});
        }
        // undirected brute: subsets of n-1 edges forming a tree
        ll exp = 0; int k = U.size();
        for (int mask = 0; mask < (1 << k); mask++) {
            if (__builtin_popcountll(mask) != n - 1) continue;
            vector<int> f(n + 1); iota(f.begin(), f.end(), 0);
            function<int(int)> fd = [&](int x) { return f[x] == x ? x : f[x] = fd(f[x]); };
            bool ok = true; ll pr = 1 % mod;
            for (int i = 0; i < k; i++) if (mask >> i & 1) {
                int a = fd(U[i][0]), b = fd(U[i][1]); if (a == b) { ok = false; break; } f[a] = b; pr = (__int128)pr * (U[i][2] % mod) % mod;
            }
            if (ok) exp = (exp + pr) % mod;
        }
        if (n == 1) exp = 1 % mod;
        assert(mt.count_trees(mod) == exp);
        int root = rnd(1, n);
        for (int out = 0; out < 2; out++) {
            // each non-root picks an arc (incoming for out-tree: arc into v from parent; in-tree: arc out of v)
            vector<vector<int>> cand(n + 1);
            for (int i = 0; i < (int)D.size(); i++) if (D[i][0] != D[i][1]) { int v = out ? D[i][1] : D[i][0]; if (v != root) cand[v].push_back(i); }
            ll e2 = 0; vector<int> ch(n + 1, -1);
            function<void(int)> rec = [&](int v) {
                if (v > n) {
                    for (int x = 1; x <= n; x++) { int y = x, st = 0; while (y != root && st <= n) { auto &a = D[ch[y]]; y = out ? a[0] : a[1]; st++; } if (y != root) return; }
                    ll pr = 1 % mod; for (int x = 1; x <= n; x++) if (x != root) pr = (__int128)pr * (D[ch[x]][2] % mod) % mod;
                    e2 = (e2 + pr) % mod; return;
                }
                if (v == root) { rec(v + 1); return; }
                for (int i : cand[v]) { ch[v] = i; rec(v + 1); }
            };
            rec(1);
            if (n == 1) e2 = 1 % mod;
            ll got = out ? mt.count_out_trees(root, mod) : mt.count_in_trees(root, mod);
            if (got != e2) { printf("bad dir out=%lld got %lld exp %lld n %lld mod %lld\n", out, got, e2, n, mod); return 1; }
        }
        cases++;
    }
    { Matrix_Tree mt(1); assert(mt.count_trees(1) == 0); }
    { vector<vector<ll>> a = {{0, 1}, {1, 0}}; assert(determinant(a, 7) == 6); assert(determinant({}, 7) == 1); }
    printf("ok %lld\n", cases);
}
