// Tree Path Hash: polynomial hash of the string read along tree path u -> v, with point updates.
// Use when: "each node has a letter; is the word on path u-v a palindrome", "are the strings on
//           paths a-b and c-d equal", "change the letter of node x", compare a path to a pattern.
// Usage: Tree_Path_Hash T(n); T.add_edge(u, v); T.build(val, root = 1);  // val[v], 1..n
//        T.get(u, v);           // hash of val[u], ..., val[lca], ..., val[v] (direction matters)
//        T.is_palindrome(u, v); T.len(u, v);  // nodes on the path
//        T.set(x, c);           // val[x] = c
//        T.hash_of(s);          // hash of any sequence s (string / vector), comparable with get()
// Handles: u == v, u ancestor of v, any root, values in [0, 2^61 - 1) (letters: use s[i] directly).
// Time: build O(n log n) | get / is_palindrome / set O(log n)
// Indexing: 1-based nodes; val has size n + 1 (val[0] unused)
// Note: one random base mod 2^61 - 1; compare len() too when lengths can differ. One tree only.

#include <bits/stdc++.h>
using namespace std;

struct Tree_Path_Hash {
    using u64 = unsigned long long;
    static constexpr u64 M = (1ULL << 61) - 1;
    static u64 mul(u64 a, u64 b) {
        __uint128_t c = (__uint128_t)a * b;
        u64 r = (u64)(c & M) + (u64)(c >> 61);
        return r >= M ? r - M : r;
    }
    static u64 add(u64 a, u64 b) { return a + b >= M ? a + b - M : a + b; }
    static u64 sub(u64 a, u64 b) { return a >= b ? a - b : a + M - b; }
    static u64 power(u64 a, u64 e) {
        u64 r = 1;
        for (; e; e >>= 1, a = mul(a, a))
            if (e & 1) r = mul(r, a);
        return r;
    }
    static u64 base() {
        static u64 B = (u64)(chrono::steady_clock::now().time_since_epoch().count() % (M - 1000))
                       + 500;
        return B;
    }

    int n, LOG, timer = 0;
    vector<vector<int>> adj, up;
    vector<int> dep, tin, tout;
    vector<u64> pw, ipw, val, fd, fu; // fd: sum val*B^dep, fu: sum val*B^-dep (Fenwick, ranges)

    Tree_Path_Hash(int n) : n(n), adj(n + 1), dep(n + 1), tin(n + 1), tout(n + 1) {
        LOG = 1;
        while ((1 << LOG) <= n + 1) LOG++;
        up.assign(LOG, vector<int>(n + 1, 0));
        pw.assign(n + 2, 1), ipw.assign(n + 2, 1);
        u64 ib = power(base(), M - 2);
        for (int i = 1; i <= n + 1; i++)
            pw[i] = mul(pw[i - 1], base()), ipw[i] = mul(ipw[i - 1], ib);
    }

    void add_edge(int u, int v) { adj[u].push_back(v), adj[v].push_back(u); }

    void bit_add(vector<u64> &f, int i, u64 x) {
        for (; i <= n; i += i & -i) f[i] = add(f[i], x);
    }
    u64 bit_get(vector<u64> &f, int i) {
        u64 r = 0;
        for (; i > 0; i -= i & -i) r = add(r, f[i]);
        return r;
    }
    void range_add(vector<u64> &f, int x, u64 d) { // add d to every node of subtree x
        bit_add(f, tin[x], d), bit_add(f, tout[x] + 1, sub(0, d));
    }
    u64 D(int v) { return v ? bit_get(fd, tin[v]) : 0; } // root..v, val * B^dep
    u64 U(int v) { return v ? bit_get(fu, tin[v]) : 0; } // root..v, val * B^-dep

    template <class V> void build(const V &values, int root = 1) {
        vector<int> it(n + 1, 0), st{root};
        timer = 0, up[0][root] = root, dep[root] = 0, tin[root] = ++timer;
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)adj[u].size()) {
                int v = adj[u][it[u]++];
                if (v == up[0][u]) continue;
                up[0][v] = u, dep[v] = dep[u] + 1, tin[v] = ++timer, st.push_back(v);
            } else tout[u] = timer, st.pop_back();
        }
        for (int k = 1; k < LOG; k++)
            for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        val.assign(n + 1, 0), fd.assign(n + 2, 0), fu.assign(n + 2, 0);
        for (int v = 1; v <= n; v++) set(v, (u64)values[v]);
    }

    void set(int x, u64 c) {
        c %= M;
        u64 d = sub(c, val[x]);
        val[x] = c;
        range_add(fd, x, mul(d, pw[dep[x]])), range_add(fu, x, mul(d, ipw[dep[x]]));
    }

    bool is_anc(int a, int u) { return tin[a] <= tin[u] && tout[u] <= tout[a]; }
    int lca(int u, int v) {
        if (is_anc(u, v)) return u;
        if (is_anc(v, u)) return v;
        for (int k = LOG - 1; k >= 0; k--)
            if (!is_anc(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }
    int len(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1; }

    u64 get(int u, int v) { // sum of s[i] * B^i, s = values along u -> v
        int l = lca(u, v), pl = (l == up[0][l]) ? 0 : up[0][l];
        u64 a = mul(sub(U(u), U(pl)), pw[dep[u]]);            // u .. l, index dep[u] - dep[a]
        int e = dep[u] - 2 * dep[l];                          // l+ .. v, index e + dep[a]
        u64 b = mul(sub(D(v), D(l)), e >= 0 ? pw[e] : ipw[-e]);
        return add(a, b);
    }

    bool is_palindrome(int u, int v) { return get(u, v) == get(v, u); }

    template <class S> u64 hash_of(const S &s) {
        u64 h = 0, p = 1;
        for (auto c : s) h = add(h, mul((u64)c % M, p)), p = mul(p, base());
        return h;
    }
};
