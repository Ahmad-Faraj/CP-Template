// Use when: facts "a[v] - a[u] = w" arrive online: report the first contradiction or a[v] - a[u];
//           same / opposite side (online bipartite), "x_u xor x_v = w".
// Usage: DSU_Weighted<> d(n); bool ok = d.unite(u, v, w); d.diff(u, v);  // false = contradiction
//        DSU_Weighted<ll, 1, 2> = DSU_Parity;  DSU_Weighted<ll, 1, -1> = DSU_Xor · nodes 1..n
// Note: diff(u, v) is only meaningful when same(u, v).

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
