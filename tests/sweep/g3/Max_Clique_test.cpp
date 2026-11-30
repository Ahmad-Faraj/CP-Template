#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Max_Clique.cpp"
using ll = long long;
mt19937 rng(16);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = it % 50 == 0 ? rnd(12, 16) : rnd(0, 9), m = n ? rnd(0, n * n) : 0;
        Max_Clique mc(n);
        vector<vector<int>> A(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++) { int u = rnd(1, n), v = rnd(1, n); mc.add_edge(u, v); if (u != v) A[u][v] = A[v][u] = 1; }
        int bc = 0, bi = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            bool c = true, s = true;
            for (int i = 0; i < n; i++) if (mask >> i & 1) for (int j = i + 1; j < n; j++) if (mask >> j & 1) { if (!A[i + 1][j + 1]) c = false; else s = false; }
            int p = __builtin_popcountll(mask);
            if (c) bc = max(bc, p); if (s) bi = max(bi, p);
        }
        auto chk = [&](vector<int> r, int want, bool clique) {
            if ((int)r.size() != want) { printf("bad size %lld want %lld n %lld clique %d\n", (ll)r.size(), want, n, clique); exit(1); }
            set<int> s(r.begin(), r.end()); assert(s.size() == r.size());
            for (int x : r) assert(x >= 1 && x <= n);
            for (int x : r) for (int y : r) if (x != y) assert(A[x][y] == clique);
        };
        chk(mc.solve(), bc, true); chk(mc.max_independent_set(), bi, false);
        cases++;
    }
    printf("ok %lld\n", cases);
}
