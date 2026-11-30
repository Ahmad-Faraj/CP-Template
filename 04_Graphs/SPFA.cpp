// Use when:
//   - negative weights and Bellman-Ford O(n m) is too slow on random / non-adversarial tests
//   - detect a negative cycle reachable from src (has_negative_cycle)
// Note: 1-based, directed. If g.neg_cycle, d is unusable.
// Note: the O(n m) worst case is constructible: use Bellman_Ford.cpp on adversarial input.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll> struct SPFA {
    struct Edge {
        int v;
        T w;
    };

    static constexpr T INF = numeric_limits<T>::max() / 4;

    int n;
    vector<vector<Edge>> adj;
    vector<T> dist;
    vector<int> par;
    bool neg_cycle = false; // set by the last shortest_path call

    SPFA(int n) : n(n), adj(n + 1), dist(n + 1, INF), par(n + 1, -1) {}

    void add_edge(int u, int v, T w, bool bidirectional = false) {
        adj[u].push_back({v, w});
        if (bidirectional) adj[v].push_back({u, w});
    }

    static bool is_inf(T d) { return d >= INF; } // true = unreachable

    // distances from src; sets neg_cycle and returns early if one is reachable
    vector<T> shortest_path(int src) {
        dist.assign(n + 1, INF);
        par.assign(n + 1, -1);
        neg_cycle = false;
        vector<int> relaxed(n + 1, 0), in_queue(n + 1, 0);
        queue<int> q;
        dist[src] = 0;
        q.push(src);
        in_queue[src] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            in_queue[u] = 0;
            for (const Edge &e : adj[u]) {
                if (dist[u] + e.w < dist[e.v]) {
                    dist[e.v] = dist[u] + e.w;
                    par[e.v] = u;
                    if (!in_queue[e.v]) {
                        if (++relaxed[e.v] >= n) {
                            neg_cycle = true;
                            return dist;
                        }
                        q.push(e.v);
                        in_queue[e.v] = 1;
                    }
                }
            }
        }
        return dist;
    }

    T shortest_path(int src, int dest) { return shortest_path(src)[dest]; } // src -> dest only

    bool has_negative_cycle(int src) { // one reachable from src
        shortest_path(src);
        return neg_cycle;
    }

    vector<int> path(int src, int dest) { // empty if unreachable, or if a negative cycle was hit
        shortest_path(src);
        if (neg_cycle || is_inf(dist[dest])) return {};
        vector<int> p;
        for (int i = dest; i != -1; i = par[i]) p.push_back(i);
        reverse(p.begin(), p.end());
        return p;
    }
};
