// Segment Tree Graph: shortest paths when edges go from a node to a whole range of nodes, from a
//                     range to a node, or from a range to a range (segment-tree helper nodes).
// Use when: "a portal from planet u to every planet in [l, r] costs w", "from any city in [l, r]
//           you can fly to v", range-to-range edges, too many edges to list (CF 786B Legacy).
// Usage: Segment_Tree_Graph g(n);
//        g.add_edge(u, v, w);              // directed u -> v
//        g.add_edge_to_range(u, l, r, w);  // u -> every v in [l, r]
//        g.add_edge_from_range(l, r, v, w);// every u in [l, r] -> v
//        g.add_edge_range(l1, r1, l2, r2, w); // every u in [l1, r1] -> every v in [l2, r2]
//        auto d = g.shortest_path(src);    // d[1..n], INF if unreachable
// Handles: l == r, overlapping ranges, multi-edges, self loops, n = 1.
// Time: each range edge O(log n) helper edges | Dijkstra O((n + E log n) log n)
// Indexing: 1-based nodes, inclusive ranges
// Note: weights must be >= 0. Node count is about 3n + (number of add_edge_range calls).
//       Memory: n = 2e5 with 2e5 range-to-range edges peaks near 350 MB; check the limit.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Segment_Tree_Graph {
    static constexpr ll INF = LLONG_MAX / 4;
    int n, sz;
    vector<vector<pair<int, ll>>> adj;

    // ids: 1..n real nodes (= leaves of both trees), then down-tree inner, up-tree inner, extra
    Segment_Tree_Graph(int n) : n(n), sz(n), adj(3 * n + 1) {
        for (int p = 1; p < sz; p++) {
            for (int c : {2 * p, 2 * p + 1}) {
                adj[down(p)].push_back({down(c), 0}); // down tree: parent -> child
                adj[up(c)].push_back({up(p), 0});     // up tree: child -> parent
            }
        }
    }

    void add_edge(int u, int v, ll w) { adj[u].push_back({v, w}); }
    void add_edge_to_range(int u, int l, int r, ll w) {
        for (int p : cover(l, r)) adj[u].push_back({down(p), w});
    }
    void add_edge_from_range(int l, int r, int v, ll w) {
        for (int p : cover(l, r)) adj[up(p)].push_back({v, w});
    }
    void add_edge_range(int l1, int r1, int l2, int r2, ll w) {
        int x = (int)adj.size();
        adj.emplace_back();
        for (int p : cover(l1, r1)) adj[up(p)].push_back({x, w});
        for (int p : cover(l2, r2)) adj[x].push_back({down(p), 0});
    }

    vector<ll> shortest_path(int src) {
        vector<ll> d(adj.size(), INF);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        d[src] = 0, pq.push({0, src});
        while (!pq.empty()) {
            auto [du, u] = pq.top();
            pq.pop();
            if (du > d[u]) continue;
            for (auto [v, w] : adj[u])
                if (du + w < d[v]) d[v] = du + w, pq.push({d[v], v});
        }
        d.resize(n + 1);
        return d;
    }

  private:
    // tree position p in [1, 2 * sz): leaves sz..2sz-1 are the real nodes 1..n
    int down(int p) { return p >= sz ? p - sz + 1 : n + p; }
    int up(int p) { return p >= sz ? p - sz + 1 : n + sz - 1 + p; }
    vector<int> cover(int l, int r) {
        vector<int> res;
        for (l += sz - 1, r += sz; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res.push_back(l++);
            if (r & 1) res.push_back(--r);
        }
        return res;
    }
};
