// Use when: "do task a before task b", any / smallest order or IMPOSSIBLE (CSES 1679),
//           longest path (CSES 1680), path counts (CSES 1681)
// Usage: g.add_edge(u, v, w = 1) = u before v; g.order() / g.lex_order() (empty = cycle)
//        g.longest_path(src) (NEG = unreachable) or longest_path() from anywhere
//        g.count_paths(src, mod); g.find_cycle() = v1..vk · 1-based
// Note: largest lex order: change greater<int> to less<int> in lex_order.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Topological_Sort {
    static constexpr ll NEG = LLONG_MIN / 4;
    int n;
    vector<vector<pair<int, ll>>> adj;
    bool has_cycle = false;

    Topological_Sort(int n) : n(n), adj(n + 1) {}

    void add_edge(int u, int v, ll w = 1) { adj[u].push_back({v, w}); }

    vector<int> indeg() const {
        vector<int> d(n + 1, 0);
        for (int u = 1; u <= n; u++)
            for (auto [v, w] : adj[u]) d[v]++;
        return d;
    }

    vector<int> order() {
        vector<int> d = indeg(), ord;
        for (int u = 1; u <= n; u++)
            if (!d[u]) ord.push_back(u);
        for (size_t i = 0; i < ord.size(); i++)
            for (auto [v, w] : adj[ord[i]])
                if (--d[v] == 0) ord.push_back(v);
        has_cycle = (int)ord.size() != n;
        if (has_cycle) ord.clear();
        return ord;
    }

    vector<int> lex_order() {
        vector<int> d = indeg(), ord;
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int u = 1; u <= n; u++)
            if (!d[u]) pq.push(u);
        while (!pq.empty()) {
            int u = pq.top();
            pq.pop();
            ord.push_back(u);
            for (auto [v, w] : adj[u])
                if (--d[v] == 0) pq.push(v);
        }
        has_cycle = (int)ord.size() != n;
        if (has_cycle) ord.clear();
        return ord;
    }

    // src = 0: a path may start anywhere (value 0 at every node)
    vector<ll> longest_path(int src = 0) {
        vector<int> ord = order();
        if (has_cycle) return {};
        vector<ll> dp(n + 1, src ? NEG : 0);
        if (src) dp[src] = 0;
        for (int u : ord) {
            if (dp[u] == NEG) continue;
            for (auto [v, w] : adj[u]) dp[v] = max(dp[v], dp[u] + w);
        }
        return dp;
    }

    // number of paths src -> v (multi-edges count separately), mod `mod`
    vector<ll> count_paths(int src, ll mod) {
        vector<int> ord = order();
        if (has_cycle) return {};
        vector<ll> c(n + 1, 0);
        c[src] = 1 % mod;
        for (int u : ord)
            for (auto [v, w] : adj[u]) c[v] = (c[v] + c[u]) % mod;
        return c;
    }

    // some directed cycle v1 -> v2 -> ... -> vk -> v1, or empty if the graph is a DAG
    vector<int> find_cycle() {
        vector<int> color(n + 1, 0), par(n + 1, 0), it(n + 1, 0);
        for (int s = 1; s <= n; s++) {
            if (color[s]) continue;
            vector<int> stk{s};
            color[s] = 1;
            while (!stk.empty()) {
                int u = stk.back();
                if (it[u] < (int)adj[u].size()) {
                    int v = adj[u][it[u]++].first;
                    if (color[v] == 0) color[v] = 1, par[v] = u, stk.push_back(v);
                    else if (color[v] == 1) { // back edge u -> v
                        vector<int> cyc;
                        for (int x = u; x != v; x = par[x]) cyc.push_back(x);
                        cyc.push_back(v);
                        reverse(cyc.begin(), cyc.end());
                        return cyc;
                    }
                } else color[u] = 2, stk.pop_back();
            }
        }
        return {};
    }
};
