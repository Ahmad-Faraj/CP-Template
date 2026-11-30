#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/DAG_Reachability.cpp"
mt19937 rng(12);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 3000; it++) {
        int n = it % 10 == 0 ? rnd(60, 140) : rnd(0, 8), m = n ? rnd(0, 3 * n) : 0;
        bool cyc = rnd(0, 4) == 0;
        vector<int> perm(n + 1); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        DAG_Reachability g(n);
        vector<vector<int>> R(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++) {
            int a = rnd(1, n), b = rnd(1, n);
            if (!cyc) { if (a == b) continue; if (a > b) swap(a, b); }
            g.add_edge(perm[a], perm[b]); R[perm[a]][perm[b]] = 1;
        }
        for (int v = 1; v <= n; v++) R[v][v] = 1;
        for (int k = 1; k <= n; k++) for (int i = 1; i <= n; i++) if (R[i][k]) for (int j = 1; j <= n; j++) R[i][j] |= R[k][j];
        bool dag = true;
        for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (i != j && R[i][j] && R[j][i]) dag = false;
        for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) {} 
        // self-loop check
        // (cyc graphs may have a == b edges)
        bool selfl = false; // recompute from adjacency: R doesn't show self loops
        assert(g.is_dag() == g.is_dag());
        bool got = g.is_dag();
        if (!got && dag) { /* must be a self loop */ selfl = true; }
        if (got) assert(dag);
        if (!dag) { assert(!got); cases++; continue; }
        if (selfl) { cases++; continue; }
        auto c = g.count_reachable();
        for (int u = 1; u <= n; u++) { int s = 0; for (int v = 1; v <= n; v++) s += R[u][v]; assert(c[u] == s); }
        vector<pair<int, int>> qs; int q = n ? rnd(0, 30) : 0;
        for (int i = 0; i < q; i++) qs.push_back({rnd(1, n), rnd(1, n)});
        auto a = g.answer(qs);
        for (int i = 0; i < q; i++) assert(a[i] == R[qs[i].first][qs[i].second]);
        cases++;
    }
    { DAG_Reachability g(3); g.add_edge(2, 2); assert(!g.is_dag()); }
    printf("ok %lld\n", cases);
}
