#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Topological_Sort.cpp"
mt19937 rng(18);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0, cyc = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 7), m = rnd(0, 12);
        bool dagg = rnd(0, 1);
        vector<int> perm(n + 1); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        Topological_Sort g(n);
        vector<array<ll, 3>> E;
        for (int i = 0; i < m; i++) {
            int a = rnd(1, n), b = rnd(1, n); ll w = rnd(-3, 3);
            if (dagg) { if (a == b) continue; if (a > b) swap(a, b); a = perm[a], b = perm[b]; }
            g.add_edge(a, b, w), E.push_back({a, b, w});
        }
        auto valid = [&](const vector<int> &o) {
            vector<int> pos(n + 1, -1); for (int i = 0; i < (int)o.size(); i++) pos[o[i]] = i;
            for (auto &e : E) if (pos[e[0]] >= pos[e[1]]) return false; return true;
        };
        vector<int> p(n); iota(p.begin(), p.end(), 1LL); vector<int> lex; 
        do { if (valid(p)) { lex = p; break; } } while (next_permutation(p.begin(), p.end()));
        bool dag = !lex.empty();
        auto o = g.order();
        assert(g.has_cycle == !dag);
        if (dag) { assert((int)o.size() == n && valid(o)); } else assert(o.empty());
        auto l = g.lex_order(); assert(l == lex);
        auto fc = g.find_cycle();
        if (dag) assert(fc.empty());
        else {
            cyc++; assert(!fc.empty());
            for (size_t i = 0; i < fc.size(); i++) { int a = fc[i], b = fc[(i + 1) % fc.size()]; bool f = false; for (auto &e : E) if (e[0] == a && e[1] == b) f = true; assert(f); }
            set<int> s(fc.begin(), fc.end()); assert(s.size() == fc.size());
            assert(g.longest_path(1).empty() && g.count_paths(1, 7).empty());
            cases++; continue;
        }
        const ll NEG = Topological_Sort::NEG;
        int src = rnd(0, n);
        // brute longest path via DFS over paths (DAG)
        vector<ll> lp(n + 1, src ? NEG : 0), cnt(n + 1, 0);
        function<void(int, ll)> dfs = [&](int u, ll d) { lp[u] = max(lp[u], d); cnt[u]++; for (auto &e : E) if (e[0] == u) dfs(e[1], d + e[2]); };
        if (src) dfs(src, 0); else for (int s = 1; s <= n; s++) dfs(s, 0);
        assert(g.longest_path(src) == lp);
        if (src) {
            ll mod = rnd(0, 1) ? 1 : 5;
            auto c = g.count_paths(src, mod);
            for (int v = 1; v <= n; v++) assert(c[v] == cnt[v] % mod);
        }
        cases++;
    }
    printf("ok %lld (cyclic %lld)\n", cases, cyc);
}
