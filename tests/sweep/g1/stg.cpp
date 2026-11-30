#include "pre.h"
#include "../../../02_Range_Query/Segment_Tree_Graph.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 8); Segment_Tree_Graph g(n); const ll INF = Segment_Tree_Graph::INF; vector<vector<ll>> w(n + 1, vector<ll>(n + 1, INF));
        int m = rnd(0, 10);
        auto e = [&](int u, int v, ll c) { w[u][v] = min(w[u][v], c); };
        for (int i = 0; i < m; i++) { int t = rnd(0, 3); ll c = rnd(0, 6); int u = rnd(1, n), v = rnd(1, n), l = rnd(1, n), r = rnd(l, n), l2 = rnd(1, n), r2 = rnd(l2, n);
            if (t == 0) { g.add_edge(u, v, c); e(u, v, c); }
            else if (t == 1) { g.add_edge_to_range(u, l, r, c); for (int x = l; x <= r; x++) e(u, x, c); }
            else if (t == 2) { g.add_edge_from_range(l, r, v, c); for (int x = l; x <= r; x++) e(x, v, c); }
            else { g.add_edge_range(l, r, l2, r2, c); for (int x = l; x <= r; x++) for (int y = l2; y <= r2; y++) e(x, y, c); } }
        int src = rnd(1, n); auto d = g.shortest_path(src); CHECK((int)d.size() == n + 1);
        vector<ll> bd(n + 1, INF); bd[src] = 0; for (int it = 0; it < n; it++) for (int u = 1; u <= n; u++) for (int v = 1; v <= n; v++) if (bd[u] < INF && w[u][v] < INF) bd[v] = min(bd[v], bd[u] + w[u][v]);
        for (int v = 1; v <= n; v++) CHECK(d[v] == bd[v]);
    }
    puts("OK");
}
