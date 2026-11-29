// Cactus: decompose a cactus (every edge on at most one cycle) into its cycles and bridges, build
//         the cactus tree, and answer shortest-distance and "cycles on the u-v path" queries.
// Use when: "each edge belongs to at most one simple cycle", "each vertex on at most one cycle"
//           (vertex cactus), "number of simple paths from u to v" (= 2^cycles_on_path),
//           shortest path queries on a cactus, DP over cycles of a cactus.
// Usage: Cactus C(n); C.add_edge(u, v, w = 1); C.build();   // C.ok = false if not an edge cactus
//        C.cycles[c] = vertices of cycle c in cycle order, cycles[c][0] = its top (closest to root)
//        C.dist(u, v);            // shortest distance, -1 if disconnected
//        C.cycles_on_path(u, v);  // cycles that every u-v simple path passes through (>= 2 nodes)
//        C.is_vertex_cactus();    // no vertex on two cycles
//        tree: node v (1..n) = vertex, node n + 1 + c = cycle c; C.par[x], C.dep[x];
//        a cycle node's parent is its top, its children are the other cycle vertices
// Handles: forests, multi-edges (a double edge is a cycle of 2), weighted edges, n = 1.
// Time: build O((n + m) log n) | dist, cycles_on_path O(log n)
// Indexing: 1-based vertices, cycles 0-based (tree node n + 1 + c)
// Note: self loops are ignored. Iterative DFS. Weights >= 0, distances in ll.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Cactus {
    int n, N = 0, LOG = 1;
    bool ok = true;
    vector<vector<array<ll, 3>>> adj; // (to, w, edge id)
    int m = 0;
    vector<vector<int>> cycles, up;
    vector<ll> clen, pos, d; // cycle length | pos[x]: from its cycle's top, cycle order | d: root
    vector<int> par, dep, cnt, comp;

    Cactus(int n) : n(n), adj(n + 1) {}
    void add_edge(int u, int v, ll w = 1) {
        if (u == v) return;
        adj[u].push_back({v, w, m}), adj[v].push_back({u, w, m}), m++;
    }

    void build() {
        vector<int> state(n + 1, 0), pv(n + 1, 0), pe(n + 1, -1), it(n + 1, 0);
        vector<ll> pw(n + 1, 0);
        vector<char> on_cyc(m, 0);
        vector<int> cyc_of(n + 1, -1); // cycle whose (non-top) member x is, via its parent edge
        vector<int> roots;
        cycles.clear(), clen.clear();
        for (int r = 1; r <= n; r++) {
            if (state[r]) continue;
            roots.push_back(r);
            vector<int> st{r};
            state[r] = 1;
            while (!st.empty()) {
                int u = st.back();
                if (it[u] == (int)adj[u].size()) { state[u] = 2, st.pop_back(); continue; }
                auto [v, w, id] = adj[u][it[u]++];
                if (id == pe[u]) continue;
                if (!state[v]) {
                    state[v] = 1, pv[v] = u, pe[v] = (int)id, pw[v] = w, st.push_back((int)v);
                } else if (state[v] == 1) { // back edge u -> ancestor v closes a cycle
                    int c = cycles.size();
                    vector<int> cyc;
                    for (int x = u; x != v; x = pv[x]) {
                        cyc.push_back(x);
                        if (on_cyc[pe[x]]) ok = false;
                        on_cyc[pe[x]] = 1, cyc_of[x] = c;
                    }
                    on_cyc[id] = 1;
                    cyc.push_back((int)v);
                    reverse(cyc.begin(), cyc.end()); // v (top), ..., u
                    cycles.push_back(cyc);
                    clen.push_back(w); // closing edge, the rest is added below
                }
            }
        }
        int C = cycles.size();
        N = n + 1 + C;
        pos.assign(N, 0), par.assign(N, 0), d.assign(N, 0), dep.assign(N, 0), cnt.assign(N, 0);
        comp.assign(N, 0);
        for (int c = 0; c < C; c++) {
            auto &cy = cycles[c];
            ll p = 0;
            for (size_t i = 1; i < cy.size(); i++) p += pw[cy[i]], pos[cy[i]] = p;
            clen[c] += p;
            par[n + 1 + c] = cy[0];
        }
        vector<vector<int>> ch(N);
        for (int x = 1; x <= n; x++) {
            if (!pv[x]) continue;
            par[x] = cyc_of[x] >= 0 ? n + 1 + cyc_of[x] : pv[x];
        }
        for (int x = 1; x < N; x++)
            if (par[x]) ch[par[x]].push_back(x);
        while ((1 << LOG) <= N) LOG++;
        up.assign(LOG, vector<int>(N, 0));
        for (int r : roots) {
            vector<int> q{r};
            par[r] = 0, up[0][r] = r, comp[r] = r;
            for (size_t h = 0; h < q.size(); h++) {
                int x = q[h];
                for (int y : ch[x]) {
                    up[0][y] = x, dep[y] = dep[x] + 1, comp[y] = r, cnt[y] = cnt[x] + (y > n);
                    if (y > n) d[y] = d[x];
                    else if (x > n) {
                        ll L = clen[x - n - 1];
                        d[y] = d[x] + min(pos[y], L - pos[y]);
                    } else d[y] = d[x] + pw[y];
                    q.push_back(y);
                }
            }
        }
        for (int k = 1; k < LOG; k++)
            for (int x = 1; x < N; x++) up[k][x] = up[k - 1][up[k - 1][x]];
    }

    int lift(int u, int k) {
        for (int b = 0; k; b++, k >>= 1)
            if (k & 1) u = up[b][u];
        return u;
    }
    int lca(int u, int v) {
        if (dep[u] < dep[v]) swap(u, v);
        u = lift(u, dep[u] - dep[v]);
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][u] != up[k][v]) u = up[k][u], v = up[k][v];
        return up[0][u];
    }

    ll dist(int u, int v) {
        if (comp[u] != comp[v]) return -1;
        int l = lca(u, v);
        if (l <= n) return d[u] + d[v] - 2 * d[l];
        int a = lift(u, dep[u] - dep[l] - 1), b = lift(v, dep[v] - dep[l] - 1);
        ll L = clen[l - n - 1], x = llabs(pos[a] - pos[b]);
        return d[u] - d[a] + d[v] - d[b] + min(x, L - x);
    }

    int cycles_on_path(int u, int v) {
        if (comp[u] != comp[v]) return -1;
        int l = lca(u, v);
        return cnt[u] + cnt[v] - 2 * cnt[l] + (l > n);
    }

    bool is_vertex_cactus() {
        vector<int> seen(n + 1, 0);
        for (auto &cy : cycles)
            for (int x : cy)
                if (seen[x]++) return false;
        return true;
    }
};
