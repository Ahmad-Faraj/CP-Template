// Weighted General Matching: maximum total weight matching in any undirected graph (weighted
//                            blossom, O(n^3)); not necessarily a maximum-cardinality matching.
// Use when: "pair up items (odd cycles allowed), each pair has a profit, maximize total profit",
//           min-cost perfect matching on a general graph (see Note), Chinese postman with many
//           odd nodes.
// Usage: Weighted_General_Matching M(n); M.add_edge(u, v, w); auto [weight, cnt] = M.solve();
//        M.match[v] : partner of v, 0 if unmatched;  M.pairs() : list of matched (u, v), u < v
// Handles: multi-edges (keeps the heaviest), isolated nodes, disconnected graphs.
// Time: O(n^3); memory O(n^2), about 16 MB at n = 400 (keep n <= ~500)
// Indexing: 1-based nodes 1..n (0 means "none")
// Note: weights must be > 0; an edge with w <= 0 is treated as absent. Min-cost PERFECT
//       matching: use w' = BIG - w with BIG > n * max w, check pairs == n / 2, cost =
//       pairs * BIG - weight. Self loops are ignored.

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Weighted_General_Matching {
    struct Edge {
        int u, v;
        ll w;
    };

    static constexpr ll INF = numeric_limits<ll>::max() / 4;

    int n, n_x;
    vector<vector<Edge>> g;
    vector<vector<int>> flower_from, flower;
    vector<int> match, slack, st, pa, S, vis;
    vector<ll> lab;
    deque<int> q;
    int vis_t = 0;

    Weighted_General_Matching(int n)
        : n(n), n_x(n), g(2 * n + 1, vector<Edge>(2 * n + 1)),
          flower_from(2 * n + 1, vector<int>(n + 1, 0)), flower(2 * n + 1),
          match(2 * n + 1, 0), slack(2 * n + 1, 0), st(2 * n + 1, 0), pa(2 * n + 1, 0),
          S(2 * n + 1, 0), vis(2 * n + 1, 0), lab(2 * n + 1, 0) {
        for (int u = 1; u <= 2 * n; u++)
            for (int v = 1; v <= 2 * n; v++) g[u][v] = Edge{u, v, 0};
    }

    void add_edge(int u, int v, ll w) {
        if (u == v) return;
        g[u][v].w = max(g[u][v].w, w);
        g[v][u].w = max(g[v][u].w, w);
    }

    ll delta(const Edge &e) { return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2; }

    void update_slack(int u, int x) {
        if (!slack[x] || delta(g[u][x]) < delta(g[slack[x]][x])) slack[x] = u;
    }
    void set_slack(int x) {
        slack[x] = 0;
        for (int u = 1; u <= n; u++)
            if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0) update_slack(u, x);
    }
    void q_push(int x) {
        if (x <= n) return q.push_back(x);
        for (int y : flower[x]) q_push(y);
    }
    void set_st(int x, int b) {
        st[x] = b;
        if (x <= n) return;
        for (int y : flower[x]) set_st(y, b);
    }
    int get_pr(int b, int xr) {
        int pr = (int)(find(flower[b].begin(), flower[b].end(), xr) - flower[b].begin());
        if (pr % 2 == 1) {
            reverse(flower[b].begin() + 1, flower[b].end());
            return (int)flower[b].size() - pr;
        }
        return pr;
    }
    void set_match(int u, int v) {
        match[u] = g[u][v].v;
        if (u <= n) return;
        Edge e = g[u][v];
        int xr = flower_from[u][e.u], pr = get_pr(u, xr);
        for (int i = 0; i < pr; i++) set_match(flower[u][i], flower[u][i ^ 1]);
        set_match(xr, v);
        rotate(flower[u].begin(), flower[u].begin() + pr, flower[u].end());
    }
    void augment(int u, int v) {
        while (true) {
            int xnv = st[match[u]];
            set_match(u, v);
            if (!xnv) return;
            set_match(xnv, st[pa[xnv]]);
            u = st[pa[xnv]], v = xnv;
        }
    }
    int get_lca(int u, int v) {
        for (++vis_t; u || v; swap(u, v)) {
            if (u == 0) continue;
            if (vis[u] == vis_t) return u;
            vis[u] = vis_t;
            u = st[match[u]];
            if (u) u = st[pa[u]];
        }
        return 0;
    }
    void add_blossom(int u, int lca, int v) {
        int b = n + 1;
        while (b <= n_x && st[b]) b++;
        if (b > n_x) n_x++;
        lab[b] = 0, S[b] = 0;
        match[b] = match[lca];
        flower[b].clear();
        flower[b].push_back(lca);
        for (int x = u, y; x != lca; x = st[pa[y]])
            flower[b].push_back(x), flower[b].push_back(y = st[match[x]]), q_push(y);
        reverse(flower[b].begin() + 1, flower[b].end());
        for (int x = v, y; x != lca; x = st[pa[y]])
            flower[b].push_back(x), flower[b].push_back(y = st[match[x]]), q_push(y);
        set_st(b, b);
        for (int x = 1; x <= n_x; x++) g[b][x].w = g[x][b].w = 0;
        for (int x = 1; x <= n; x++) flower_from[b][x] = 0;
        for (int xs : flower[b]) {
            for (int x = 1; x <= n_x; x++)
                if (g[b][x].w == 0 || delta(g[xs][x]) < delta(g[b][x]))
                    g[b][x] = g[xs][x], g[x][b] = g[x][xs];
            for (int x = 1; x <= n; x++)
                if (flower_from[xs][x]) flower_from[b][x] = xs;
        }
        set_slack(b);
    }
    void expand_blossom(int b) { // S[b] == 1
        for (int y : flower[b]) set_st(y, y);
        int xr = flower_from[b][g[b][pa[b]].u], pr = get_pr(b, xr);
        for (int i = 0; i < pr; i += 2) {
            int xs = flower[b][i], xns = flower[b][i + 1];
            pa[xs] = g[xns][xs].u;
            S[xs] = 1, S[xns] = 0;
            slack[xs] = 0, set_slack(xns);
            q_push(xns);
        }
        S[xr] = 1, pa[xr] = pa[b];
        for (int i = pr + 1; i < (int)flower[b].size(); i++) {
            int xs = flower[b][i];
            S[xs] = -1, set_slack(xs);
        }
        st[b] = 0;
    }
    bool on_found_edge(const Edge &e) {
        int u = st[e.u], v = st[e.v];
        if (S[v] == -1) {
            pa[v] = e.u, S[v] = 1;
            int nu = st[match[v]];
            slack[v] = slack[nu] = 0;
            S[nu] = 0, q_push(nu);
        } else if (S[v] == 0) {
            int lca = get_lca(u, v);
            if (!lca) return augment(u, v), augment(v, u), true;
            add_blossom(u, lca, v);
        }
        return false;
    }
    bool matching() {
        fill(S.begin(), S.begin() + n_x + 1, -1);
        fill(slack.begin(), slack.begin() + n_x + 1, 0);
        q.clear();
        for (int x = 1; x <= n_x; x++)
            if (st[x] == x && !match[x]) pa[x] = 0, S[x] = 0, q_push(x);
        if (q.empty()) return false;
        while (true) {
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                if (S[st[u]] == 1) continue;
                for (int v = 1; v <= n; v++)
                    if (g[u][v].w > 0 && st[u] != st[v]) {
                        if (delta(g[u][v]) == 0) {
                            if (on_found_edge(g[u][v])) return true;
                        } else update_slack(u, st[v]);
                    }
            }
            ll d = INF;
            for (int b = n + 1; b <= n_x; b++)
                if (st[b] == b && S[b] == 1) d = min(d, lab[b] / 2);
            for (int x = 1; x <= n_x; x++)
                if (st[x] == x && slack[x]) {
                    if (S[x] == -1) d = min(d, delta(g[slack[x]][x]));
                    else if (S[x] == 0) d = min(d, delta(g[slack[x]][x]) / 2);
                }
            for (int u = 1; u <= n; u++) {
                if (S[st[u]] == 0) {
                    if (lab[u] <= d) return false;
                    lab[u] -= d;
                } else if (S[st[u]] == 1) lab[u] += d;
            }
            for (int b = n + 1; b <= n_x; b++)
                if (st[b] == b) {
                    if (S[st[b]] == 0) lab[b] += d * 2;
                    else if (S[st[b]] == 1) lab[b] -= d * 2;
                }
            q.clear();
            for (int x = 1; x <= n_x; x++)
                if (st[x] == x && slack[x] && st[slack[x]] != x && delta(g[slack[x]][x]) == 0)
                    if (on_found_edge(g[slack[x]][x])) return true;
            for (int b = n + 1; b <= n_x; b++)
                if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
        }
        return false;
    }

    pair<ll, int> solve() { // {total weight, number of matched pairs}; call once
        fill(match.begin(), match.end(), 0);
        n_x = n;
        for (int u = 0; u <= n; u++) st[u] = u, flower[u].clear();
        ll w_max = 0;
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++) {
                flower_from[u][v] = (u == v ? u : 0);
                w_max = max(w_max, g[u][v].w);
            }
        for (int u = 1; u <= n; u++) lab[u] = w_max;
        int cnt = 0;
        while (matching()) cnt++;
        ll ans = 0;
        for (int u = 1; u <= n; u++)
            if (match[u] && match[u] < u) ans += g[u][match[u]].w;
        return {ans, cnt};
    }

    vector<pair<int, int>> pairs() {
        vector<pair<int, int>> res;
        for (int u = 1; u <= n; u++)
            if (match[u] > u) res.push_back({u, match[u]});
        return res;
    }
};
