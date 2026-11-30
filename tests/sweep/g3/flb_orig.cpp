// Flow Lower Bounds: flows where every edge must carry between lo and hi units (L-R flow):
//                    feasible circulation, max flow and min flow with lower bounds.
// Use when: "each road must be used at least l and at most r times", "every edge at least once"
//           (min flow, lo = 1), demands / supplies with ranges, "is there a valid assignment".
// Usage: Flow_Lower_Bounds F(n); F.add_edge(u, v, lo, hi, id = -1);
//        bool ok = F.feasible();        // circulation: no source / sink
//        ll f = F.max_flow(s, t);       // -1 if no flow meets the bounds
//        ll f = F.min_flow(s, t);       // -1 if no flow meets the bounds
//        F.flow_of(id);                 // after any of the three: actual flow on edge id (>= lo)
// Handles: lo = 0 edges, lo = hi (forced edges), multi-edges, self loops, s / t with lower-bound
//          edges touching them.
// Time: one or two Dinic runs: O(V^2 * E)
// Indexing: any; nodes 0..n+9 are valid (like Max_Flow_Dinic.cpp). Edge ids >= 0 are yours.
// Note: needs 0 <= lo <= hi. Each call rebuilds the network, so they can be called in any order.
//       Dinic's dfs recurses up to V deep.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Flow_Lower_Bounds {
    struct Dinic { // copy of 04_Graphs/Max_Flow_Dinic.cpp core
        static constexpr ll inf = 1LL << 61;
        struct edge {
            int to, rev;
            ll flow, w;
            int id;
        };
        int n, s, t;
        vector<int> d, done;
        vector<vector<edge>> g;
        Dinic(int n = 0) : n(n), g(n) {}
        void add_edge(int u, int v, ll w, int id = -1) {
            int a = g[u].size(), b = g[v].size() + (u == v);
            g[u].push_back({v, b, 0, w, id});
            g[v].push_back({u, a, 0, 0, -2});
        }
        bool bfs() {
            d.assign(n, -1);
            d[s] = 0;
            queue<int> q;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto &e : g[u])
                    if (d[e.to] == -1 && e.flow < e.w) d[e.to] = d[u] + 1, q.push(e.to);
            }
            return d[t] != -1;
        }
        ll dfs(int u, ll flow) {
            if (u == t) return flow;
            for (int &i = done[u]; i < (int)g[u].size(); i++) {
                edge &e = g[u][i];
                if (e.w <= e.flow || d[e.to] != d[u] + 1) continue;
                ll nw = dfs(e.to, min(flow, e.w - e.flow));
                if (nw > 0) {
                    e.flow += nw, g[e.to][e.rev].flow -= nw;
                    return nw;
                }
            }
            return 0;
        }
        ll max_flow(int _s, int _t) {
            s = _s, t = _t;
            ll flow = 0;
            while (bfs()) {
                done.assign(n, 0);
                while (ll nw = dfs(s, inf)) flow += nw;
            }
            return flow;
        }
    };

    struct E {
        int u, v;
        ll lo, hi;
        int id;
    };
    int n, S, T; // S, T: the helper super source / sink
    vector<E> edges;
    Dinic D;
    map<int, pair<int, int>> where; // id -> (node, index in D.g[node])
    map<int, ll> low;

    Flow_Lower_Bounds(int n) : n(n + 10), S(n + 10), T(n + 11) {}

    void add_edge(int u, int v, ll lo, ll hi, int id = -1) { edges.push_back({u, v, lo, hi, id}); }

    // builds the network; s >= 0 adds t -> s with infinite capacity. true if feasible.
    bool run_feasible(int s, int t, pair<int, int> &ts_edge) {
        D = Dinic(n + 2);
        where.clear(), low.clear();
        vector<ll> excess(n + 2, 0);
        for (auto &e : edges) {
            if (e.id >= 0) where[e.id] = {e.u, (int)D.g[e.u].size()}, low[e.id] = e.lo;
            D.add_edge(e.u, e.v, e.hi - e.lo, e.id);
            excess[e.v] += e.lo, excess[e.u] -= e.lo;
        }
        if (s >= 0) ts_edge = {t, (int)D.g[t].size()}, D.add_edge(t, s, Dinic::inf);
        ll need = 0;
        for (int v = 0; v < n; v++) {
            if (excess[v] > 0) D.add_edge(S, v, excess[v]), need += excess[v];
            if (excess[v] < 0) D.add_edge(v, T, -excess[v]);
        }
        return D.max_flow(S, T) == need;
    }

    bool feasible() {
        pair<int, int> x;
        return run_feasible(-1, -1, x);
    }

    ll max_flow(int s, int t) {
        pair<int, int> ts;
        if (!run_feasible(s, t, ts)) return -1;
        return D.max_flow(s, t); // residual s -> t flow = the full answer (cancels t -> s too)
    }

    ll min_flow(int s, int t) {
        pair<int, int> ts;
        if (!run_feasible(s, t, ts)) return -1;
        auto &e = D.g[ts.first][ts.second];
        ll f = e.flow;
        e.w = e.flow = 0, D.g[e.to][e.rev].flow = 0; // remove t -> s
        return f - D.max_flow(t, s);
    }

    ll flow_of(int id) {
        auto [u, i] = where[id];
        return low[id] + D.g[u][i].flow;
    }
};
