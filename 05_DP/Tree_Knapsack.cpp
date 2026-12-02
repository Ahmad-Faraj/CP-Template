// Use when:
//   - "pick exactly k nodes; a node can be picked only if its parent is picked", max total value
//   - "keep k nodes connected to the root", "take k courses, each needs its prerequisite"
//   - any dp[v][j] over j items in the subtree: copy the merge loop (O(n K), not O(n K^2))
// Usage: T(n, K); T.add_edge(u, v); T.val[v] = x; auto d = T.solve(root);
//        d[j] = best value with j picked nodes (root picked when j > 0), NEG if impossible.
// Note: 1-based. Forest: add node 0 with val 0 joined to every root, solve(0), read d[k + 1].

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Tree_Knapsack {
    static constexpr ll NEG = LLONG_MIN / 4;
    int n, K;
    vector<vector<int>> adj;
    vector<ll> val;

    Tree_Knapsack(int n, int K) : n(n), K(K), adj(n + 1), val(n + 1, 0) {}

    void add_edge(int u, int v) { adj[u].push_back(v), adj[v].push_back(u); }

    vector<ll> solve(int root) {
        vector<int> order, par(n + 1, -1), st = {root};
        par[root] = 0;
        while (!st.empty()) { // iterative DFS: no stack overflow on a path
            int u = st.back();
            st.pop_back(), order.push_back(u);
            for (int v : adj[u])
                if (par[v] == -1 && v != root) par[v] = u, st.push_back(v);
        }
        vector<vector<ll>> dp(n + 1);
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int u = order[i];
            vector<ll> cur = {0};
            if (K >= 1) cur.push_back(val[u]);
            for (int c : adj[u]) {
                if (c == par[u]) continue;
                vector<ll> &d = dp[c];
                int sz = min<int>(K, cur.size() - 1 + d.size() - 1);
                vector<ll> nw(sz + 1, NEG);
                nw[0] = 0;
                for (int a = 1; a < (int)cur.size(); a++) // merge: sizes capped at K
                    for (int b = 0; b < (int)d.size() && a + b <= sz; b++)
                        if (cur[a] > NEG && d[b] > NEG) nw[a + b] = max(nw[a + b], cur[a] + d[b]);
                cur.swap(nw);
                vector<ll>().swap(d);
            }
            dp[u] = cur;
        }
        vector<ll> res = dp[root];
        res.resize(K + 1, NEG);
        return res;
    }
};
