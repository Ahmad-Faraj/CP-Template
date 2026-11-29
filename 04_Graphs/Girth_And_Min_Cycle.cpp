// Girth And Min Cycle: shortest cycle of a graph (girth), the shortest cycle through each vertex,
//                      and the shortest cycle through each edge; weighted or unweighted.
// Use when: "length of the shortest cycle", "girth", "cheapest round trip through city v",
//           "for each road, the shortest cycle that uses it", n * m up to ~1e8 (unweighted BFS).
// Usage: Girth_And_Min_Cycle g(n, directed = false); g.add_edge(u, v, w = 1);  // returns edge id
//        g.min_cycle();               // shortest cycle overall (girth when all w = 1), -1 if none
//        g.through_vertex(s);         // shortest cycle containing s, -1 if none
//        g.each_vertex();             // vector, index 1..n
//        g.each_edge();               // vector, index = edge id 0..m-1 (shortest cycle using it)
// Handles: undirected or directed, multi-edges (cycle of 2), self loops (cycle of w), disconnected.
// Time: through_vertex O(m) BFS if every w = 1, else O(m log n) | min_cycle, each_vertex,
//       each_edge: n of those
// Indexing: 1-based nodes, 0-based edge ids in insertion order
// Note: weights >= 0. Undirected cycles are simple (no edge used twice).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Girth_And_Min_Cycle {
    static constexpr ll INF = LLONG_MAX / 4;
    int n;
    bool directed, unit = true;
    struct E { int u, v; ll w; };
    vector<E> es;
    vector<vector<pair<int, int>>> adj, radj; // (to, edge id); radj = reversed (directed only)
    vector<ll> d;
    vector<int> pe, br; // parent edge, branch (child of the source the tree path starts with)

    Girth_And_Min_Cycle(int n, bool directed = false)
        : n(n), directed(directed), adj(n + 1), radj(n + 1) {}

    int add_edge(int u, int v, ll w = 1) {
        int id = es.size();
        es.push_back({u, v, w});
        if (w != 1) unit = false;
        adj[u].push_back({v, id});
        if (directed) radj[v].push_back({u, id});
        else if (u != v) adj[v].push_back({u, id});
        return id;
    }

    void sp(int s) { // shortest path tree from s
        d.assign(n + 1, INF), pe.assign(n + 1, -1), br.assign(n + 1, 0);
        d[s] = 0, br[s] = s;
        auto relax = [&](int u, int v, int id, ll nd) {
            if (nd >= d[v]) return false;
            d[v] = nd, pe[v] = id, br[v] = (u == s ? v : br[u]);
            return true;
        };
        if (unit) {
            vector<int> q{s};
            for (size_t h = 0; h < q.size(); h++) {
                int u = q[h];
                for (auto [v, id] : adj[u])
                    if (relax(u, v, id, d[u] + 1)) q.push_back(v);
            }
            return;
        }
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du != d[u]) continue;
            for (auto [v, id] : adj[u])
                if (relax(u, v, id, du + es[id].w)) pq.push({d[v], v});
        }
    }

    // undirected: best[b] = cheapest edge leaving branch b (not its tree edge), as a cycle cost
    vector<ll> branch_best(int s) {
        vector<ll> best(n + 1, INF);
        for (int id = 0; id < (int)es.size(); id++) {
            auto [u, v, w] = es[id];
            if (u == v || d[u] >= INF || d[v] >= INF || br[u] == br[v]) continue;
            if (pe[u] == id || pe[v] == id) continue;
            ll c = d[u] + d[v] + w;
            if (u != s) best[br[u]] = min(best[br[u]], c);
            if (v != s) best[br[v]] = min(best[br[v]], c);
        }
        return best;
    }

    ll self_loop(int s) {
        ll r = INF;
        for (auto [v, id] : adj[s])
            if (v == s) r = min(r, es[id].w);
        return r;
    }

    ll through_vertex(int s) {
        sp(s);
        ll r = self_loop(s);
        if (directed) {
            for (auto [u, id] : radj[s])
                if (u != s && d[u] < INF) r = min(r, d[u] + es[id].w);
        } else {
            auto best = branch_best(s);
            for (int v = 1; v <= n; v++) r = min(r, best[v]);
        }
        return r >= INF ? -1 : r;
    }

    vector<ll> each_vertex() {
        vector<ll> r(n + 1, -1);
        for (int s = 1; s <= n; s++) r[s] = through_vertex(s);
        return r;
    }

    ll min_cycle() {
        ll r = INF;
        for (int s = 1; s <= n; s++) {
            ll c = through_vertex(s);
            if (c != -1) r = min(r, c);
        }
        return r >= INF ? -1 : r;
    }

    vector<ll> each_edge() {
        int m = es.size();
        vector<ll> r(m, INF);
        for (int s = 1; s <= n; s++) {
            bool any = false;
            for (int id = 0; id < m; id++) any = any || (directed ? es[id].v : es[id].u) == s;
            if (!any) continue;
            sp(s);
            vector<ll> best;
            if (!directed) best = branch_best(s);
            for (int id = 0; id < m; id++) {
                auto [u, v, w] = es[id];
                if (u == v) { r[id] = w; continue; }
                if (directed) { // u -> v, cycle = w + dist(v, u); source is v
                    if (v == s && d[u] < INF) r[id] = d[u] + w;
                } else if (u == s) { // cycle = w + dist(u, v) avoiding this edge
                    if (pe[v] == id) r[id] = best[v];
                    else if (d[v] < INF) r[id] = d[v] + w;
                }
            }
        }
        for (auto &x : r)
            if (x >= INF) x = -1;
        return r;
    }
};
