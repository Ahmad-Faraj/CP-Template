// Boruvka MST: minimum spanning forest by rounds of "every component takes its cheapest outgoing
//              edge"; the generic run() works on implicit graphs too.
// Use when: the graph is implicit / complete and you can find each component's cheapest edge to
//           the rest fast (XOR-MST with a trie, "cost = a_i + a_j", "|x_i - x_j|" with sorting).
// Usage: Boruvka_MST b(n); b.add_edge(u, v, w); ll c = b.build();          // explicit edges
//        ll c = b.run([&](const vector<int> &comp) {                       // implicit graph
//            vector<tuple<ll, int, int>> cand; /* (w, u, v), comp[u] != comp[v] */ return cand;
//        });
//        b.is_spanning(); b.chosen (list of {w, u, v}); b.comp_of(v)
// Handles: disconnected graphs (stops when a round merges nothing), multi-edges, self loops,
//          negative weights, ties (candidates are merged in sorted (w, u, v) order).
// Time: O(log n) rounds; build O((n + m) log n); run = rounds * (your cheapest() cost)
// Indexing: 1-based nodes 1..n; comp[v] is the root id (in 1..n) of v's component
// Note: in run(), return for every component at least its cheapest edge to another component
//       (extra candidates are fine). Returning nothing for a component that still has an outgoing
//       edge ends the algorithm early with a non-minimal forest.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Boruvka_MST {
    int n, comps;
    vector<int> parent;
    vector<array<ll, 3>> edges;  // {w, u, v} from add_edge
    vector<array<ll, 3>> chosen; // the spanning forest edges {w, u, v}
    ll total = 0;

    Boruvka_MST(int n) : n(n), comps(n), parent(n + 1) { iota(parent.begin(), parent.end(), 0); }

    void add_edge(int u, int v, ll w) { edges.push_back({w, u, v}); }

    int comp_of(int v) {
        while (parent[v] != v) v = parent[v] = parent[parent[v]];
        return v;
    }

    // cheapest(comp) -> vector<tuple<ll,int,int>> of candidate edges (w, u, v)
    template <class F> ll run(F cheapest) {
        while (comps > 1) {
            vector<int> comp(n + 1);
            for (int v = 1; v <= n; v++) comp[v] = comp_of(v);
            auto cand = cheapest(comp);
            // keep the cheapest candidate per component
            vector<int> best(n + 1, -1);
            auto better = [&](int i, int j) { return j == -1 || cand[i] < cand[j]; };
            for (int i = 0; i < (int)cand.size(); i++) {
                auto [w, u, v] = cand[i];
                int cu = comp[u], cv = comp[v];
                if (cu == cv) continue;
                if (better(i, best[cu])) best[cu] = i;
                if (better(i, best[cv])) best[cv] = i;
            }
            vector<int> pick;
            for (int c = 1; c <= n; c++)
                if (best[c] != -1) pick.push_back(best[c]);
            sort(pick.begin(), pick.end(), [&](int i, int j) { return cand[i] < cand[j]; });
            int merged = 0;
            for (int i : pick) {
                auto [w, u, v] = cand[i];
                int a = comp_of(u), b = comp_of(v);
                if (a == b) continue;
                parent[a] = b;
                comps--, merged++;
                total += w;
                chosen.push_back({w, u, v});
            }
            if (!merged) break; // the rest is disconnected
        }
        return total;
    }

    ll build() { // Boruvka on the add_edge edges
        return run([&](const vector<int> &comp) {
            vector<int> best(n + 1, -1);
            for (int i = 0; i < (int)edges.size(); i++) {
                int cu = comp[edges[i][1]], cv = comp[edges[i][2]];
                if (cu == cv) continue;
                if (best[cu] == -1 || edges[i] < edges[best[cu]]) best[cu] = i;
                if (best[cv] == -1 || edges[i] < edges[best[cv]]) best[cv] = i;
            }
            vector<tuple<ll, int, int>> cand;
            for (int c = 1; c <= n; c++)
                if (best[c] != -1) {
                    auto &e = edges[best[c]];
                    cand.push_back({e[0], (int)e[1], (int)e[2]});
                }
            return cand;
        });
    }

    bool is_spanning() { return comps <= 1; }
    int component_count() { return comps; }
};
