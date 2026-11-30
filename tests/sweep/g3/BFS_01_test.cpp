#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/BFS_01.cpp"
mt19937 rng(5);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 8), m = rnd(0, 14);
        BFS_01 g(n);
        vector<tuple<int, int, int, bool>> E;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 1); bool b = rnd(0, 1);
            g.add_edge(u, v, w, b), E.push_back({u, v, w, b});
        }
        vector<int> srcs; int k = rnd(0, 3);
        for (int i = 0; i < k; i++) srcs.push_back(rnd(1, n));
        auto d = k == 1 && rnd(0, 1) ? g.run(srcs[0]) : g.run(srcs);
        const ll INF = BFS_01::INF;
        vector<ll> b(n + 1, INF);
        for (int s : srcs) b[s] = 0;
        for (int r = 0; r < n + 2; r++)
            for (auto [u, v, w, bi] : E) {
                if (b[u] < INF) b[v] = min(b[v], b[u] + w);
                if (bi && b[v] < INF) b[u] = min(b[u], b[v] + w);
            }
        for (int v = 1; v <= n; v++) {
            assert(d[v] == b[v]);
            auto p = g.path(v);
            if (b[v] == INF) { assert(p.empty()); continue; }
            assert(!p.empty() && p.back() == v && b[p[0]] == 0);
            ll c = 0; // each step must be an edge, cost sum = d
            for (size_t i = 0; i + 1 < p.size(); i++) {
                ll best = INF;
                for (auto [u, x, w, bi] : E)
                    if ((u == p[i] && x == p[i + 1]) || (bi && x == p[i] && u == p[i + 1]))
                        best = min(best, w);
                assert(best < INF); c += best;
            }
            assert(c == d[v]);
        }
        // grid
        int R = rnd(1, 5), C = rnd(1, 5);
        vector<vector<int>> cell(R, vector<int>(C));
        for (auto &r : cell) for (auto &x : r) x = rnd(-1, 1);
        auto cost = [&](int r, int c, int nr, int nc) -> int { return cell[nr][nc]; };
        vector<pair<int, int>> gs; int gk = rnd(0, 3);
        for (int i = 0; i < gk; i++) gs.push_back({rnd(0, R - 1), rnd(0, C - 1)});
        auto D = grid_bfs01(R, C, gs, cost);
        vector<vector<ll>> B(R, vector<ll>(C, INF));
        for (auto [r, c] : gs) B[r][c] = 0;
        for (int rep = 0; rep < R * C + 2; rep++)
            for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (B[r][c] < INF) {
                int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
                for (int q = 0; q < 4; q++) {
                    int nr = r + dr[q], nc = c + dc[q];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C || cell[nr][nc] < 0) continue;
                    B[nr][nc] = min(B[nr][nc], B[r][c] + cell[nr][nc]);
                }
            }
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
            assert(D[r][c] == (B[r][c] == INF ? -1 : B[r][c]));
        cases++;
    }
    printf("ok %lld\n", cases);
}
