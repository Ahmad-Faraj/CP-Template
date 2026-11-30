#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Manhattan_MST.cpp"
signed main() {
    mt19937_64 rng(8); int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 9 + (it < 50 ? 0 : 1), R = it % 3 == 0 ? 2 : it % 3 == 1 ? 6 : (int)1e9;
        vector<pair<ll,ll>> P(n);
        for (auto &[x, y] : P) x = (ll)(rng() % (2 * R + 1)) - R, y = (ll)(rng() % (2 * R + 1)) - R;
        if (it % 17 == 0) for (auto &p : P) p.second = p.first; // collinear diag
        if (it % 19 == 0) for (auto &p : P) p = P[0];
        auto [cost, tree] = manhattan_mst(P);
        ll want = 0; vector<ll> d(n, LLONG_MAX); vector<char> in(n, 0);
        if (n) d[0] = 0;
        for (int r = 0; r < n; r++) {
            int b = -1; for (int i = 0; i < n; i++) if (!in[i] && (b < 0 || d[i] < d[b])) b = i;
            in[b] = 1; want += d[b];
            for (int i = 0; i < n; i++) d[i] = min(d[i], llabs(P[i].first - P[b].first) + llabs(P[i].second - P[b].second));
        }
        if (cost != want) { printf("bad it %lld %lld %lld\n", it, cost, want); return 1; }
        assert((int)tree.size() == max(0LL, n - 1));
        ll s = 0; for (auto e : tree) { s += e[0]; assert(e[0] == llabs(P[e[1]].first - P[e[2]].first) + llabs(P[e[1]].second - P[e[2]].second)); }
        assert(s == cost);
        cases++;
    }
    printf("ok %lld\n", cases);
}
