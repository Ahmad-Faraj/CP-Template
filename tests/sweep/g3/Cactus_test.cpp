#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Cactus.cpp"
mt19937 rng(7);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
int n; vector<array<int, 3>> E; // u v w (no self loops)
vector<vector<int>> cycs; // edge index sets of simple cycles
void enum_cycles() {
    cycs.clear(); int m = E.size();
    for (int mask = 1; mask < (1 << m); mask++) {
        if (__builtin_popcount(mask) < 2) continue;
        vector<int> deg(n + 1, 0), f(n + 1); iota(f.begin(), f.end(), 0);
        function<int(int)> fd = [&](int x) { return f[x] == x ? x : f[x] = fd(f[x]); };
        vector<int> es;
        for (int i = 0; i < m; i++) if (mask >> i & 1) {
            es.push_back(i); deg[E[i][0]]++, deg[E[i][1]]++; f[fd(E[i][0])] = fd(E[i][1]);
        }
        bool okc = true; int root = -1;
        for (int v = 1; v <= n; v++) if (deg[v]) {
            if (deg[v] != 2) okc = false;
            if (root == -1) root = fd(v); else if (fd(v) != root) okc = false;
        }
        if (okc) cycs.push_back(es);
    }
}
ll cntpaths(int u, int t, vector<int> &vis) {
    if (u == t) return 1;
    ll r = 0;
    for (auto &e : E) for (int s = 0; s < 2; s++) {
        int a = s ? e[1] : e[0], b = s ? e[0] : e[1];
        if (a == u && !vis[b]) { vis[b] = 1; r += cntpaths(b, t, vis); vis[b] = 0; }
    }
    return r;
}
signed main() {
    int cases = 0, bad = 0;
    for (int it = 0; it < 6000; it++) {
        n = rnd(1, 8); E.clear();
        bool gen = rnd(0, 2) > 0; // generated cactus vs random graph
        vector<int> lab(n + 1); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin() + 1, lab.end(), rng);
        int W = rnd(0, 1) ? 1 : 5;
        if (gen) {
            int have = 1;
            while (have < n) {
                if (rnd(0, 3) == 0) { have++; continue; } // new component root
                int top = rnd(1, have);
                if (rnd(0, 1)) { have++; E.push_back({top, have, rnd(0, W)}); }
                else {
                    int k = rnd(1, min(4LL, n - have)); int prev = top;
                    for (int i = 0; i < k; i++) { have++; E.push_back({prev, have, rnd(0, W)}); prev = have; }
                    E.push_back({prev, top, rnd(0, W)});
                }
            }
            for (auto &e : E) e[0] = lab[e[0]], e[1] = lab[e[1]];
        } else {
            int m = rnd(0, 9);
            for (int i = 0; i < m; i++) { int u = rnd(1, n), v = rnd(1, n); if (u != v) E.push_back({u, v, rnd(0, W)}); }
        }
        if (E.size() > 11) continue;
        shuffle(E.begin(), E.end(), rng);
        Cactus C(n);
        int loops = rnd(0, 2);
        vector<array<int, 3>> order = E;
        for (int i = 0; i < loops; i++) { int v = rnd(1, n); C.add_edge(v, v, 3); }
        for (auto &e : E) { if (rnd(0, 1)) C.add_edge(e[0], e[1], e[2]); else C.add_edge(e[1], e[0], e[2]); }
        C.build();
        enum_cycles();
        vector<int> uses(E.size(), 0); bool cac = true;
        for (auto &c : cycs) for (int i : c) if (uses[i]++) cac = false;
        assert(C.ok == cac);
        if (!cac) { cases++; continue; }
        assert(C.cycles.size() == cycs.size());
        // vertex cactus
        vector<int> vc(n + 1, 0); bool vcac = true;
        for (auto &c : cycs) { set<int> vs; for (int i : c) vs.insert(E[i][0]), vs.insert(E[i][1]); for (int v : vs) if (vc[v]++) vcac = false; }
        assert(C.is_vertex_cactus() == vcac);
        // each C.cycles entry is a cycle in order
        for (auto &cy : C.cycles) { set<int> s(cy.begin(), cy.end()); assert(s.size() == cy.size()); }
        // dist via Floyd
        const ll INF = 1e18;
        vector<vector<ll>> d(n + 1, vector<ll>(n + 1, INF));
        for (int v = 1; v <= n; v++) d[v][v] = 0;
        for (auto &e : E) d[e[0]][e[1]] = d[e[1]][e[0]] = min(d[e[0]][e[1]], e[2]);
        for (int k = 1; k <= n; k++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++)
            if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int u = 1; u <= n; u++) for (int v = 1; v <= n; v++) {
            ll got = C.dist(u, v), exp = d[u][v] == INF ? -1 : d[u][v];
            if (got != exp) { printf("dist bad %lld %lld got %lld exp %lld\n", u, v, got, exp); bad++; }
            int cp = C.cycles_on_path(u, v);
            if (exp == -1) { assert(cp == -1); continue; }
            vector<int> vis(n + 1, 0); vis[u] = 1;
            ll np = cntpaths(u, v, vis);
            if (np != (1LL << cp)) { printf("cop bad %lld %lld got %lld paths %lld\n", u, v, cp, np); bad++; }
        }
        if (bad) { for (auto &e : E) printf("%lld %lld %lld\n", e[0], e[1], e[2]); return 1; }
        cases++;
    }
    printf("ok %lld\n", cases);
}
