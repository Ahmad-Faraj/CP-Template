// DSU Weighted: union-find that keeps every node's potential relative to its root, so it can
// answer a[v] - a[u] and reject constraints that contradict earlier ones.
// Use when: "a[v] - a[u] = w" facts arrive online and you must report the first contradiction,
//           "u and v are on opposite sides / same side" (parity, online bipartite check),
//           "x_u xor x_v = w" facts (XOR potentials), "is the answer determined yet".
// Usage: DSU_Weighted<> d(n);           // exact differences, nodes 1..n
//        DSU_Weighted<ll, 1, 2> p(n);   // parity: w and diff in {0, 1} (alias DSU_Parity)
//        DSU_Weighted<ll, 1, -1> x(n);  // XOR potentials: a[u] ^ a[v] = w (alias DSU_Xor)
//        bool ok = d.unite(u, v, w);    // records a[v] - a[u] = w; false = contradiction
//        d.same(u, v); d.diff(u, v);    // diff = a[v] - a[u], only meaningful when same(u, v)
//        d.size(u); d.components;
// Handles: repeated / redundant facts (true if consistent), u == v (w must be 0), negative w,
//          exact (Mod = 0), modulo M (Mod = M > 0), XOR (Mod = -1).
// Time: unite / same / diff O(alpha(n)) amortized
// Indexing: Base = 1 (default) nodes 1..n; DSU_Weighted<ll, 0> for 0..n-1
// Note: a failed unite changes nothing, so you may keep going after a contradiction.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll, int Base = 1, ll Mod = 0> struct DSU_Weighted {
    int n, components;
    vector<int> parent, comp_size;
    vector<T> weight; // a[node] - a[parent] (or xor)

    DSU_Weighted(int n)
        : n(n), components(n), parent(n + Base), comp_size(n + Base, 1), weight(n + Base, T()) {
        iota(parent.begin(), parent.end(), 0);
    }

    static T norm(T x) { return Mod > 0 ? (x % (T)Mod + (T)Mod) % (T)Mod : x; }
    static T op(T a, T b) { return Mod < 0 ? (a ^ b) : norm(a + b); } // compose
    static T inv_op(T a, T b) { return Mod < 0 ? (a ^ b) : norm(a - b); } // a - b

    int find(int u) { // root of u; afterwards weight[u] = a[u] - a[root]
        if (parent[u] == u) return u;
        int r = find(parent[u]); // depth <= log n thanks to union by size
        weight[u] = op(weight[u], weight[parent[u]]);
        return parent[u] = r;
    }

    bool same(int u, int v) { return find(u) == find(v); }

    T diff(int u, int v) { // a[v] - a[u] (a[u] ^ a[v] in XOR mode); requires same(u, v)
        find(u), find(v);
        return inv_op(weight[v], weight[u]);
    }

    bool unite(int u, int v, T w) { // a[v] - a[u] = w; false if it contradicts known facts
        w = norm(w);
        int ru = find(u), rv = find(v);
        if (ru == rv) return inv_op(weight[v], weight[u]) == w;
        if (comp_size[ru] > comp_size[rv]) swap(ru, rv), swap(u, v), w = inv_op(T(), w);
        parent[ru] = rv;
        weight[ru] = inv_op(inv_op(weight[v], weight[u]), w);
        comp_size[rv] += comp_size[ru];
        components--;
        return true;
    }

    int size(int u) { return comp_size[find(u)]; }
};

using DSU_Parity = DSU_Weighted<ll, 1, 2>; // unite(u, v, 1) = "different side"; 0 = "same side"
using DSU_Xor = DSU_Weighted<ll, 1, -1>;   // unite(u, v, w) = "a[u] xor a[v] = w"
