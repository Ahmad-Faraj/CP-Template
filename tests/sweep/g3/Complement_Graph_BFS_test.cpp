#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "04_Graphs/Complement_Graph_BFS.cpp"
mt19937 rng(10);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 8), m = rnd(0, 30);
        Complement_Graph_BFS g(n);
        vector<vector<int>> miss(n + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++) { int u = rnd(1, n), v = rnd(1, n); g.add_edge(u, v); miss[u][v] = miss[v][u] = 1; }
        vector<int> srcs; int k = rnd(0, 3); for (int i = 0; i < k; i++) srcs.push_back(rnd(1, n));
        auto d = g.bfs(srcs);
        vector<int> b(n + 1, -1); deque<int> q;
        for (int s : srcs) if (b[s] < 0) b[s] = 0, q.push_back(s);
        while (!q.empty()) { int u = q.front(); q.pop_front(); for (int v = 1; v <= n; v++) if (v != u && !miss[u][v] && b[v] < 0) b[v] = b[u] + 1, q.push_back(v); }
        for (int v = 1; v <= n; v++) assert(d[v] == b[v]);
        auto [cnt, comp] = g.components();
        vector<int> f(n + 1); iota(f.begin(), f.end(), 0);
        function<int(int)> fd = [&](int x) { return f[x] == x ? x : f[x] = fd(f[x]); };
        int c2 = n;
        for (int u = 1; u <= n; u++) for (int v = u + 1; v <= n; v++) if (!miss[u][v] && fd(u) != fd(v)) f[fd(u)] = fd(v), c2--;
        assert(cnt == c2);
        for (int u = 1; u <= n; u++) { assert(comp[u] >= 1 && comp[u] <= cnt); for (int v = 1; v <= n; v++) assert((comp[u] == comp[v]) == (fd(u) == fd(v))); }
        auto sz = g.sizes(comp, cnt); int s = 0; for (int i = 1; i <= cnt; i++) { assert(sz[i] > 0); s += sz[i]; } assert(s == n);
        cases++;
    }
    printf("ok %lld\n", cases);
}
