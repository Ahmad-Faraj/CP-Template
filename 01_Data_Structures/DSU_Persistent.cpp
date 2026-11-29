// DSU Persistent: union-find whose past states can be queried (partial) or branched from (full).
// Use when: "were u and v connected after the first t unions", "earliest time u, v joined"
//           (binary search on t), "size of u's group at time t" -> DSU_Partially_Persistent;
//           "start from version k and add an edge" / version tree of DSUs -> DSU_Fully_Persistent.
// Usage: DSU_Partially_Persistent d(n);  int t = d.unite(u, v);   // t = time of this call (1, 2..)
//        d.same(u, v, t); d.find(u, t); d.size(u, t);  d.now;    // time 0 = no unions yet
//        DSU_Fully_Persistent f(n);       // version 0 = all singletons
//        int nv = f.unite(ver, u, v);    // new version = ver + edge (u, v), ver is untouched
//        f.same(ver, u, v); f.find(ver, u); f.size(ver, u); f.components(ver);
// Handles: no-op unites (still get a time / version), any branching order of versions.
// Time: partial: unite / same O(log n), size O(log n) | full: every op O(log^2 n), memory
//       O((n + q) log n)
// Indexing: nodes 1..n (0 is unused); versions / times are integers starting at 0
// Note: no path compression on purpose (it would destroy history); union by size keeps depth
//       O(log n).

#include <bits/stdc++.h>
using namespace std;

struct DSU_Partially_Persistent {
    vector<vector<pair<int, int>>> par; // per node: (parent or -size, from_time) history
    int now = 0;

    DSU_Partially_Persistent(int n) : par(n + 1, vector<pair<int, int>>{{-1, 0}}) {}

    int find(int u, int t) { // root of u after the first t unite calls
        while (par[u].back().first >= 0 && par[u].back().second <= t) u = par[u].back().first;
        return u;
    }

    bool same(int u, int v, int t) { return find(u, t) == find(v, t); }

    int size(int u, int t) { // size of u's group at time t
        u = find(u, t);
        auto &h = par[u];
        int i = (int)(upper_bound(h.begin(), h.end(), make_pair(INT_MAX, t),
                                [](const pair<int, int> &a, const pair<int, int> &b) {
                                    return a.second < b.second;
                                }) - h.begin()) - 1;
        return -h[i].first;
    }

    int unite(int u, int v) { // returns the time stamp of this call (even when u, v were joined)
        ++now;
        u = find(u, now), v = find(v, now);
        if (u == v) return now;
        if (-par[u].back().first < -par[v].back().first) swap(u, v);
        par[u].push_back({par[u].back().first + par[v].back().first, now});
        par[v].push_back({u, now});
        return now;
    }
};

struct DSU_Fully_Persistent {
    // persistent array over positions 1..n: value < 0 means root with size -value, else parent
    vector<int> L, R, V, roots, comps;
    int n;

    DSU_Fully_Persistent(int n) : n(n) {
        roots.push_back(build(1, n));
        comps.push_back(n);
    }

    int node(int l, int r, int v) {
        L.push_back(l), R.push_back(r), V.push_back(v);
        return (int)(V.size()) - 1;
    }
    int build(int b, int e) {
        if (b == e) return node(0, 0, -1);
        int m = (b + e) / 2;
        int lc = build(b, m), rc = build(m + 1, e);
        return node(lc, rc, 0);
    }
    int get(int x, int i) {
        int b = 1, e = n;
        while (b < e) {
            int m = (b + e) / 2;
            if (i <= m) x = L[x], e = m;
            else x = R[x], b = m + 1;
        }
        return V[x];
    }
    int set(int x, int i, int v, int b, int e) {
        if (b == e) return node(0, 0, v);
        int m = (b + e) / 2;
        if (i <= m) {
            int c = set(L[x], i, v, b, m);
            return node(c, R[x], 0);
        }
        int c = set(R[x], i, v, m + 1, e);
        return node(L[x], c, 0);
    }

    int find(int ver, int u) {
        int r = roots[ver];
        for (int p; (p = get(r, u)) >= 0;) u = p;
        return u;
    }
    bool same(int ver, int u, int v) { return find(ver, u) == find(ver, v); }
    int size(int ver, int u) { return -get(roots[ver], find(ver, u)); }
    int components(int ver) { return comps[ver]; }

    int unite(int ver, int u, int v) { // returns the id of the new version
        int r = roots[ver];
        u = find(ver, u), v = find(ver, v);
        if (u == v) {
            roots.push_back(r), comps.push_back(comps[ver]);
            return (int)(roots.size()) - 1;
        }
        int su = -get(r, u), sv = -get(r, v);
        if (su < sv) swap(u, v), swap(su, sv);
        r = set(r, v, u, 1, n);
        r = set(r, u, -(su + sv), 1, n);
        roots.push_back(r), comps.push_back(comps[ver] - 1);
        return (int)(roots.size()) - 1;
    }
};
