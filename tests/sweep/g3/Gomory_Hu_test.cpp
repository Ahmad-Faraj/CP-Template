#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Gomory_Hu.cpp"
signed main() {
    mt19937 rng(5); int cases = 0;
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 7 + 1, m = rng() % 12; bool big = it % 10 == 0;
        Gomory_Hu G(n); vector<array<int,3>> E;
        for (int i = 0; i < m; i++) {
            int u = rng() % n + 1, v = rng() % n + 1, c = big ? (int)1e15 + rng() % 5 : rng() % 4;
            E.push_back({u, v, c}); G.add_edge(u, v, c);
        }
        auto tree = G.build(); assert((int)tree.size() == n - 1);
        auto ap = G.all_pairs();
        for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) {
            int best = LLONG_MAX;
            for (int mask = 0; mask < (1 << n); mask++) {
                if (!(mask >> (a - 1) & 1) || (mask >> (b - 1) & 1)) continue;
                int c = 0;
                for (auto [u, v, w] : E) if (((mask >> (u - 1)) ^ (mask >> (v - 1))) & 1) c += w;
                best = min(best, c);
            }
            int x = G.min_cut(a, b), y = ap[a][b], z = ap[b][a];
            if (x != best || y != best || z != best) { printf("it %lld %lld-%lld got %lld %lld %lld want %lld\n", it, a, b, x, y, z, best); return 1; }
        }
        cases++;
    }
    printf("ok %lld\n", cases);
}
