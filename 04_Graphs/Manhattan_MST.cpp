// Manhattan MST: minimum spanning tree of points where an edge costs |x1 - x2| + |y1 - y2|.
// Use when: "connect all points, cost = Manhattan distance", n up to 2e5 (O(n^2) edges too many),
//           "max over Chebyshev" after rotating (x + y, x - y).
// Usage: auto [cost, tree] = manhattan_mst(pts); // pts: vector<pair<ll,ll>>; tree: {w, i, j}
//        manhattan_candidates(pts);              // the <= 4n candidate edges, run any MST on them
// Handles: duplicate points (edge of weight 0), n = 1 (no edges), negative coordinates.
// Time: O(n log n)
// Indexing: point indices 0-based in input order
// Note: coordinates up to ~1e9 fit easily; weights are ll.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<array<ll, 3>> manhattan_candidates(vector<pair<ll, ll>> ps) {
    int n = ps.size();
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    vector<array<ll, 3>> edges;
    for (int k = 0; k < 4; k++) {
        sort(id.begin(), id.end(), [&](int i, int j) {
            return ps[i].first - ps[j].first < ps[j].second - ps[i].second;
        });
        map<ll, int> sweep;
        for (int i : id) {
            for (auto it = sweep.lower_bound(-ps[i].second); it != sweep.end(); sweep.erase(it++)) {
                int j = it->second;
                ll dx = ps[i].first - ps[j].first, dy = ps[i].second - ps[j].second;
                if (dy > dx) break;
                edges.push_back({dx + dy, i, j});
            }
            sweep[-ps[i].second] = i;
        }
        for (auto &p : ps) {
            if (k & 1) p.first = -p.first;
            else swap(p.first, p.second);
        }
    }
    return edges;
}

pair<ll, vector<array<ll, 3>>> manhattan_mst(const vector<pair<ll, ll>> &ps) {
    auto edges = manhattan_candidates(ps);
    sort(edges.begin(), edges.end());
    vector<int> p(ps.size());
    iota(p.begin(), p.end(), 0);
    auto find = [&](int x) {
        while (p[x] != x) x = p[x] = p[p[x]];
        return x;
    };
    ll cost = 0;
    vector<array<ll, 3>> tree;
    for (auto &e : edges) {
        int a = find(e[1]), b = find(e[2]);
        if (a == b) continue;
        p[a] = b, cost += e[0], tree.push_back(e);
    }
    return {cost, tree};
}
