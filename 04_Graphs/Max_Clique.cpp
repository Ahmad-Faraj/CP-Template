// Max Clique: largest set of pairwise adjacent nodes (and, on the complement, the largest
//             independent set / smallest vertex cover).
// Use when: n <= ~150: "largest group where everyone knows everyone", "most nodes with no edge
//           between any two" (complement), "minimum vertex cover" = n - max independent set.
// Usage: Max_Clique mc(n); mc.add_edge(u, v); vector<int> c = mc.solve();       // node list
//        vector<int> s = mc.max_independent_set();                             // complement
// Handles: n = 0, empty graph (answer 1 node), multi-edges, self loops (ignored).
// Time: exponential; ~1 s for n = 155 dense random graphs, much faster on sparse ones
// Indexing: 1-based nodes 1..n
// Note: n <= MAXN (EDIT MAXN for bigger, the bitset size).

#include <bits/stdc++.h>
using namespace std;

struct Max_Clique {
    static const int MAXN = 200; // EDIT
    using B = bitset<MAXN>;
    int n;
    vector<B> adj;

    Max_Clique(int n) : n(n), adj(n) {}

    void add_edge(int u, int v) {
        if (u == v) return;
        adj[u - 1][v - 1] = adj[v - 1][u - 1] = 1;
    }

    struct Solver { // KACTL MaxCliqueDyn
        double limit = 0.025, pk = 0;
        struct Vertex {
            int i, d = 0;
        };
        using vv = vector<Vertex>;
        vector<B> e;
        vv V;
        vector<vector<int>> C;
        vector<int> qmax, q, S, old;
        void init(vv &r) {
            for (auto &v : r) v.d = 0;
            for (auto &v : r)
                for (auto j : r) v.d += e[v.i][j.i];
            sort(r.begin(), r.end(), [](auto a, auto b) { return a.d > b.d; });
            int mxD = r[0].d;
            for (int i = 0; i < (int)r.size(); i++) r[i].d = min(i, mxD) + 1;
        }
        void expand(vv &R, int lev = 1) {
            S[lev] += S[lev - 1] - old[lev];
            old[lev] = S[lev - 1];
            while (R.size()) {
                if (q.size() + R.back().d <= qmax.size()) return;
                q.push_back(R.back().i);
                vv T;
                for (auto v : R)
                    if (e[R.back().i][v.i]) T.push_back({v.i});
                if (T.size()) {
                    if (S[lev]++ / ++pk < limit) init(T);
                    int j = 0, mxk = 1, mnk = max<int>((int)qmax.size() - (int)q.size() + 1, 1);
                    C[1].clear(), C[2].clear();
                    for (auto v : T) {
                        int k = 1;
                        auto f = [&](int i) { return e[v.i][i]; };
                        while (any_of(C[k].begin(), C[k].end(), f)) k++;
                        if (k > mxk) mxk = k, C[mxk + 1].clear();
                        if (k < mnk) T[j++].i = v.i;
                        C[k].push_back(v.i);
                    }
                    if (j > 0) T[j - 1].d = 0;
                    for (int k = mnk; k <= mxk; k++)
                        for (int i : C[k]) T[j].i = i, T[j++].d = k;
                    expand(T, lev + 1);
                } else if (q.size() > qmax.size()) qmax = q;
                q.pop_back(), R.pop_back();
            }
        }
        Solver(const vector<B> &conn) : e(conn), C(e.size() + 1), S(C.size()), old(S) {
            for (int i = 0; i < (int)e.size(); i++) V.push_back({i});
        }
        vector<int> run() {
            if (V.empty()) return {};
            init(V), expand(V);
            return qmax;
        }
    };

    static vector<int> clique_of(const vector<B> &g) {
        Solver s(g);
        vector<int> r = s.run();
        if (r.empty() && !g.empty()) r = {0};
        for (int &x : r) x++;
        sort(r.begin(), r.end());
        return r;
    }

    vector<int> solve() const { return clique_of(adj); }

    vector<int> max_independent_set() const {
        vector<B> comp(n);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (i != j && !adj[i][j]) comp[i][j] = 1;
        return clique_of(comp);
    }
};
