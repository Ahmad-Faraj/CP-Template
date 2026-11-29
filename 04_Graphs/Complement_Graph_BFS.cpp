// Complement Graph BFS: BFS distances and components in the COMPLEMENT of a sparse graph.
// Use when: "roads exist between every pair except the m listed", "u and v are friends unless
//           ...", complete graph minus m edges, n and m up to 2e5 (the complement has ~n^2 edges).
// Usage: Complement_Graph_BFS g(n); g.add_edge(u, v);  // an edge MISSING from the complement
//        auto d = g.bfs({s1, s2, ...});  // d[v] = complement distance from the nearest source, -1
//        auto [cnt, comp] = g.components();  // comp[v] in 1..cnt; g.sizes(comp, cnt) -> sizes
// Handles: multi-edges and self loops in the input, n = 1, several sources, isolated nodes.
// Time: O(n + m) per bfs / components (each remaining node is either removed or charged to an edge)
// Indexing: 1-based nodes 1..n; comp ids 1..cnt
// Note: answers are for the complement graph (u, v adjacent iff u != v and no listed edge u-v).

#include <bits/stdc++.h>
using namespace std;

struct Complement_Graph_BFS {
    int n;
    vector<vector<int>> adj;
    Complement_Graph_BFS(int n) : n(n), adj(n + 1) {}
    void add_edge(int u, int v) { adj[u].push_back(v), adj[v].push_back(u); }

    // runs BFS from srcs over nodes still in `rest`; calls visit(v, from) for each new node
    template <class F> void run(vector<int> &rest, vector<int> q, vector<int> &mark, int &stamp,
                                F visit) {
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h];
            ++stamp;
            for (int v : adj[u]) mark[v] = stamp;
            vector<int> keep;
            for (int v : rest) {
                if (mark[v] == stamp) keep.push_back(v);
                else visit(v, u), q.push_back(v);
            }
            rest.swap(keep);
            if (rest.empty()) break;
        }
    }

    vector<int> bfs(const vector<int> &srcs) {
        vector<int> d(n + 1, -1), mark(n + 1, 0), rest, q;
        int stamp = 0;
        for (int s : srcs)
            if (d[s] == -1) d[s] = 0, q.push_back(s);
        for (int v = 1; v <= n; v++)
            if (d[v] == -1) rest.push_back(v);
        run(rest, q, mark, stamp, [&](int v, int u) { d[v] = d[u] + 1; });
        return d;
    }

    pair<int, vector<int>> components() {
        vector<int> comp(n + 1, 0), mark(n + 1, 0), rest;
        int stamp = 0, cnt = 0;
        for (int v = n; v >= 1; v--) rest.push_back(v);
        while (!rest.empty()) {
            int s = rest.back();
            rest.pop_back();
            comp[s] = ++cnt;
            run(rest, {s}, mark, stamp, [&](int v, int) { comp[v] = cnt; });
        }
        return {cnt, comp};
    }

    vector<int> sizes(const vector<int> &comp, int cnt) {
        vector<int> s(cnt + 1, 0);
        for (int v = 1; v <= n; v++) s[comp[v]]++;
        return s;
    }
};
