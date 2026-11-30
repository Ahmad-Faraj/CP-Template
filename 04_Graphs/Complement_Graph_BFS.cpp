// Use when:
//   - "there is a road between every pair of cities except these m"
//   - n up to 2e5, so the n^2 real edges cannot be built
// Note: 1-based. add_edge adds a MISSING edge; d[v] = -1 = unreachable; comp[v] in 1..cnt.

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

    vector<int> bfs(const vector<int> &srcs) { // returns d[v] = distance to the nearest source
        vector<int> d(n + 1, -1), mark(n + 1, 0), rest, q;
        int stamp = 0;
        for (int s : srcs)
            if (d[s] == -1) d[s] = 0, q.push_back(s);
        for (int v = 1; v <= n; v++)
            if (d[v] == -1) rest.push_back(v);
        run(rest, q, mark, stamp, [&](int v, int u) { d[v] = d[u] + 1; });
        return d;
    }

    pair<int, vector<int>> components() { // returns {cnt, comp}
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

    vector<int> sizes(const vector<int> &comp, int cnt) { // returns s[c] = size of component c
        vector<int> s(cnt + 1, 0);
        for (int v = 1; v <= n; v++) s[comp[v]]++;
        return s;
    }
};
