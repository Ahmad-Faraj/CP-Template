// Use when: "count triangles / 4-cycles (rectangles of edges)", m up to ~2e5
// Usage: ll t = cc.triangles(); ll q = cc.four_cycles() · 1-based; the graph is made simple
// Time: O(m sqrt m)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Cycle_Count {
    int n;
    vector<vector<int>> g;
    bool built = false;
    vector<vector<int>> out; // edges oriented low rank -> high rank, rank = (degree, id)

    Cycle_Count(int n) : n(n), g(n + 1) {}

    void add_edge(int u, int v) {
        if (u == v) return;
        g[u].push_back(v), g[v].push_back(u), built = false;
    }

    bool lower(int a, int b) const { // rank(a) < rank(b)
        return g[a].size() != g[b].size() ? g[a].size() < g[b].size() : a < b;
    }

    void build() {
        if (built) return;
        for (auto &v : g) sort(v.begin(), v.end()), v.erase(unique(v.begin(), v.end()), v.end());
        out.assign(n + 1, {});
        for (int u = 1; u <= n; u++)
            for (int v : g[u])
                if (lower(u, v)) out[u].push_back(v);
        built = true;
    }

    ll triangles() {
        build();
        vector<int> mark(n + 1, 0);
        ll cnt = 0;
        for (int u = 1; u <= n; u++) {
            for (int v : out[u]) mark[v] = u;
            for (int v : out[u])
                for (int w : out[v])
                    if (mark[w] == u) cnt++;
        }
        return cnt;
    }

    ll four_cycles() {
        build();
        vector<ll> c(n + 1, 0);
        ll cnt = 0;
        for (int a = 1; a <= n; a++) { // a = the opposite corner of the highest-rank node v
            for (int b : g[a])
                for (int v : out[b])
                    if (lower(a, v)) cnt += c[v]++;
            for (int b : g[a])
                for (int v : out[b]) c[v] = 0;
        }
        return cnt;
    }
};
