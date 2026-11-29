// Prufer Code: labelled tree <-> Prufer sequence (length n - 2), plus labelled-tree counting.
// Use when: "count labelled trees on n nodes" (n^(n-2)), "trees where node i has degree d_i",
//           "add edges to connect k components" (s_1 * ... * s_k * n^(k-2)), build a tree from a
//           sequence, random labelled tree (random sequence -> decode).
// Usage: vector<int> code = prufer_encode(n, edges);      // edges: vector<pair<int,int>>
//        vector<pair<int,int>> edges = prufer_decode(code); // n = code.size() + 2
//        count_labeled_trees(n, mod); count_with_degrees(deg, mod); count_connect(sizes, n, mod);
// Handles: n = 1 and n = 2 (empty code), any edge order; degrees in code = deg[v] - 1 times.
// Time: encode / decode O(n) | counting O(n log mod)
// Indexing: 1-based labels 1..n; deg is 1-based too (deg[0] ignored)
// Note: decode of an empty code gives the 2-node tree. mod must be prime for count_with_degrees.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> prufer_encode(int n, const vector<pair<int, int>> &edges) {
    if (n <= 2) return {};
    vector<vector<int>> adj(n + 1);
    for (auto [u, v] : edges) adj[u].push_back(v), adj[v].push_back(u);
    vector<int> par(n + 1, 0), deg(n + 1), stk{n}; // root at n: n is never removed
    vector<char> seen(n + 1, 0);
    seen[n] = 1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        for (int v : adj[u])
            if (!seen[v]) seen[v] = 1, par[v] = u, stk.push_back(v);
    }
    int ptr = 0;
    for (int i = 1; i <= n; i++) {
        deg[i] = adj[i].size();
        if (deg[i] == 1 && ptr == 0) ptr = i;
    }
    vector<int> code;
    int leaf = ptr;
    for (int it = 0; it < n - 2; it++) {
        int nx = par[leaf];
        code.push_back(nx);
        if (--deg[nx] == 1 && nx < ptr) leaf = nx;
        else {
            ptr++;
            while (deg[ptr] != 1) ptr++;
            leaf = ptr;
        }
    }
    return code;
}

vector<pair<int, int>> prufer_decode(const vector<int> &code) {
    int n = code.size() + 2;
    vector<int> deg(n + 1, 1);
    for (int x : code) deg[x]++;
    int ptr = 1;
    while (deg[ptr] != 1) ptr++;
    int leaf = ptr;
    vector<pair<int, int>> edges;
    for (int v : code) {
        edges.push_back({leaf, v});
        if (--deg[v] == 1 && v < ptr) leaf = v;
        else {
            ptr++;
            while (deg[ptr] != 1) ptr++;
            leaf = ptr;
        }
    }
    edges.push_back({leaf, n}); // the two nodes left are leaf and n
    return edges;
}

ll prufer_pow(ll b, ll e, ll mod) {
    ll r = 1 % mod;
    b %= mod;
    if (b < 0) b += mod;
    for (; e > 0; e >>= 1, b = b * b % mod)
        if (e & 1) r = r * b % mod;
    return r;
}

ll count_labeled_trees(ll n, ll mod) { return n <= 2 ? 1 % mod : prufer_pow(n, n - 2, mod); }

// trees on n = deg.size() - 1 labelled nodes where node i has degree deg[i] (0 if impossible)
ll count_with_degrees(const vector<int> &deg, ll mod) {
    int n = deg.size() - 1;
    if (n == 1) return deg[1] == 0 ? 1 % mod : 0;
    ll total = 0;
    for (int i = 1; i <= n; i++) {
        if (deg[i] < 1) return 0;
        total += deg[i] - 1;
    }
    if (total != n - 2) return 0;
    ll num = 1, den = 1; // (n - 2)! / prod (deg[i] - 1)!
    for (int i = 1; i <= n - 2; i++) num = num * i % mod;
    for (int i = 1; i <= n; i++)
        for (int j = 2; j < deg[i]; j++) den = den * j % mod;
    return num * prufer_pow(den, mod - 2, mod) % mod;
}

// ways to add k - 1 edges joining k components of sizes s_1..s_k (n nodes total) into one tree
ll count_connect(const vector<ll> &sizes, ll n, ll mod) {
    int k = sizes.size();
    if (k == 1) return 1 % mod;
    ll r = prufer_pow(n, k - 2, mod);
    for (ll s : sizes) r = r * (s % mod) % mod;
    return r;
}
