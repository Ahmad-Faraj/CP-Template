// BFS 01: shortest paths when every edge costs 0 or 1 (deque BFS), from one or many sources.
// Use when: "minimum number of walls to break / doors to open / direction changes", "cost 0 to
//           go straight, 1 to turn", multi-source "distance to the nearest monster / exit".
// Usage: BFS_01 g(n); g.add_edge(u, v, w, bidirectional = true);   // w is 0 or 1
//        auto d = g.run({s1, s2, ...}); g.path(t);                  // path from its nearest source
//        auto D = grid_bfs01(R, C, {{r, c}, ...}, cost);            // grid version
//          cost(r, c, nr, nc) -> 0 / 1, or -1 if the move is blocked (walls, out of range is
//          already checked); D[r][c] = -1 if unreachable
// Handles: multi-source, plain BFS (all w = 1), 0-weight cycles, unreachable nodes (dist = INF).
// Time: O(n + m) | grid O(R * C)
// Indexing: graph 1-based nodes 1..n; grid 0-based (r, c)
// Note: weights other than 0/1 break it (use Dijkstra.cpp). Grid moves are 4-directional; EDIT
//       DR / DC for 8 directions or knight moves.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct BFS_01 {
    static constexpr ll INF = LLONG_MAX / 4;
    int n;
    vector<vector<pair<int, int>>> adj;
    vector<ll> dist;
    vector<int> par;

    BFS_01(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, int w, bool bidirectional = true) {
        adj[u].push_back({v, w});
        if (bidirectional) adj[v].push_back({u, w});
    }

    vector<ll> run(const vector<int> &srcs) {
        dist.assign(n + 1, INF), par.assign(n + 1, -1);
        deque<int> dq;
        for (int s : srcs) dist[s] = 0, dq.push_back(s);
        while (!dq.empty()) {
            int u = dq.front();
            dq.pop_front();
            for (auto [v, w] : adj[u])
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w, par[v] = u;
                    w ? dq.push_back(v) : dq.push_front(v);
                }
        }
        return dist;
    }
    vector<ll> run(int src) { return run(vector<int>{src}); }

    vector<int> path(int t) { // after run(): nearest source .. t, empty if unreachable
        if (dist[t] == INF) return {};
        vector<int> p;
        for (int v = t; v != -1; v = par[v]) p.push_back(v);
        reverse(p.begin(), p.end());
        return p;
    }
};

template <typename F>
vector<vector<int>> grid_bfs01(int R, int C, const vector<pair<int, int>> &srcs, F cost) {
    const int DR[] = {-1, 1, 0, 0}, DC[] = {0, 0, -1, 1}; // EDIT: moves
    const int K = sizeof(DR) / sizeof(DR[0]);
    vector<vector<int>> d(R, vector<int>(C, -1));
    deque<pair<int, int>> dq;
    for (auto [r, c] : srcs) d[r][c] = 0, dq.push_back({r, c});
    while (!dq.empty()) {
        auto [r, c] = dq.front();
        dq.pop_front();
        for (int k = 0; k < K; k++) {
            int nr = r + DR[k], nc = c + DC[k];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int w = cost(r, c, nr, nc);
            if (w < 0) continue;
            if (d[nr][nc] == -1 || d[r][c] + w < d[nr][nc]) {
                d[nr][nc] = d[r][c] + w;
                w ? dq.push_back({nr, nc}) : dq.push_front({nr, nc});
            }
        }
    }
    return d;
}
