#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Cycle_Count.cpp"
mt19937 rng(11);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 8), m = rnd(0, 30);
        Cycle_Count cc(n);
        vector<vector<int>> A(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++) { int u = rnd(1, n), v = rnd(1, n); cc.add_edge(u, v); if (u != v) A[u][v] = A[v][u] = 1; }
        ll t = 0, q = 0;
        for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) for (int c = b + 1; c <= n; c++) t += A[a][b] && A[b][c] && A[a][c];
        for (int a = 1; a <= n; a++) for (int b = 1; b <= n; b++) for (int c = 1; c <= n; c++) for (int d = 1; d <= n; d++) {
            set<int> s{a, b, c, d}; if (s.size() < 4) continue;
            if (A[a][b] && A[b][c] && A[c][d] && A[d][a]) q++;
        }
        q /= 8;
        bool order = rnd(0, 1);
        ll gt = order ? cc.triangles() : 0, gq = cc.four_cycles(); if (!order) gt = cc.triangles();
        assert(gt == t && gq == q);
        // add edges after a query (built flag)
        int u = rnd(1, n), v = rnd(1, n); cc.add_edge(u, v); if (u != v) A[u][v] = A[v][u] = 1;
        t = 0; for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) for (int c = b + 1; c <= n; c++) t += A[a][b] && A[b][c] && A[a][c];
        assert(cc.triangles() == t);
        cases++;
    }
    printf("ok %lld\n", cases);
}
