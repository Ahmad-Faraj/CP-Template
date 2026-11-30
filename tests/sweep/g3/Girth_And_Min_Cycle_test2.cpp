#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Girth_And_Min_Cycle.cpp"
const int INF = LLONG_MAX / 4;
int n, m; bool dir; vector<array<int,3>> E;
vector<int> bv, be; int bmin;
vector<int> pv, pe; vector<char> inV, inE;
vector<vector<pair<int,int>>> adj;
void rec(int s, int u, int len) {
    for (auto [v, id] : adj[u]) {
        if (inE[id]) continue;
        int nl = len + E[id][2];
        if (v == s) {
            bmin = min(bmin, nl);
            for (int x : pv) bv[x] = min(bv[x], nl);
            for (int e : pe) be[e] = min(be[e], nl);
            be[id] = min(be[id], nl);
            continue;
        }
        if (inV[v]) continue;
        inV[v] = 1, inE[id] = 1, pv.push_back(v), pe.push_back(id);
        rec(s, v, nl);
        inV[v] = 0, inE[id] = 0, pv.pop_back(), pe.pop_back();
    }
}
signed main() {
    mt19937 rng(4); int cases = 0;
    for (int it = 0; it < 5000; it++) {
        n = rng() % 8 + 1; m = rng() % 13; dir = rng() % 2; bool unit = rng() % 2;
        E.clear(); adj.assign(n + 1, {});
        Girth_And_Min_Cycle g(n, dir);
        for (int i = 0; i < m; i++) {
            int u = rng() % n + 1, v = rng() % n + 1, w = unit ? 1 : rng() % 5;
            if (rng() % 4 && u == v) v = v % n + 1;
            E.push_back({u, v, w}); assert(g.add_edge(u, v, w) == i);
            adj[u].push_back({v, i}); if (!dir && u != v) adj[v].push_back({u, i});
        }
        bv.assign(n + 1, INF); be.assign(m, INF); bmin = INF;
        inV.assign(n + 1, 0); inE.assign(m, 0);
        for (int s = 1; s <= n; s++) { inV[s] = 1; pv = {s}; pe.clear(); rec(s, s, 0); inV[s] = 0; }
        auto fix = [](int x) { return x >= INF ? -1 : x; };
        int got = g.min_cycle();
        if (got != fix(bmin)) { printf("min_cycle it %lld got %lld want %lld\n", it, got, fix(bmin)); return 1; }
        auto ev = g.each_vertex();
        for (int v = 1; v <= n; v++) if (ev[v] != fix(bv[v])) { printf("vertex it %lld v %lld got %lld want %lld\n", it, v, ev[v], fix(bv[v])); return 1; }
        for (int v = 1; v <= n; v++) assert(g.through_vertex(v) == fix(bv[v]));
        auto ee = g.each_edge();
        for (int e = 0; e < m; e++) if (ee[e] != fix(be[e])) {
            printf("edge it %lld dir %lld e %lld got %lld want %lld\n", it, (int)dir, e, ee[e], fix(be[e]));
            for (auto [u,v,w]:E) printf("%lld %lld %lld\n",u,v,w); return 1; }
        cases++;
    }
    printf("ok %lld\n", cases);
}
