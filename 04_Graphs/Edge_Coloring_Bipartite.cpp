// Use when:
//   - "fewest rounds, each person in at most one meeting per round": rounds = max degree
//   - schedule teacher-class lessons into the fewest time slots
// Note: left 1..nl, right 1..nr; color[id] in 0..D-1, edge ids 0-based in add order.
// Time: O(m * (n + D)), memory O((nl + nr) * D)

#include <bits/stdc++.h>
using namespace std;

struct Edge_Coloring_Bipartite {
    int nl, nr;
    vector<pair<int, int>> edges; // (left, right)
    vector<int> color;

    Edge_Coloring_Bipartite(int nl, int nr) : nl(nl), nr(nr) {}

    void add_edge(int l, int r) { edges.push_back({l, r}); } // left l, right r; id = add order

    int solve() { // returns D = max degree, fills color
        int m = (int)edges.size(), D = 0;
        vector<int> deg(nl + nr + 1, 0);
        for (auto [l, r] : edges) D = max({D, ++deg[l], ++deg[nl + r]});
        // at[x][c] = edge id with colour c at node x (left x = l, right x = nl + r), -1 if free
        vector<vector<int>> at(nl + nr + 1, vector<int>(D, -1));
        color.assign(m, -1);
        auto other = [&](int id, int x) { return x == edges[id].first ? nl + edges[id].second
                                                                      : edges[id].first; };
        auto free_col = [&](int x) {
            int c = 0;
            while (at[x][c] != -1) c++;
            return c;
        };
        for (int id = 0; id < m; id++) {
            int u = edges[id].first, v = nl + edges[id].second;
            int a = free_col(u), b = free_col(v);
            if (at[v][a] != -1) {
                // flip the a/b alternating path from v; it never reaches u
                vector<int> path;
                int x = v, c = a;
                while (at[x][c] != -1) {
                    int e = at[x][c];
                    path.push_back(e);
                    x = other(e, x);
                    c = (c == a ? b : a);
                }
                for (int e : path) {
                    at[edges[e].first][color[e]] = -1;
                    at[nl + edges[e].second][color[e]] = -1;
                }
                for (int e : path) {
                    color[e] = (color[e] == a ? b : a);
                    at[edges[e].first][color[e]] = e;
                    at[nl + edges[e].second][color[e]] = e;
                }
            }
            color[id] = a;
            at[u][a] = at[v][a] = id;
        }
        return D;
    }
};
