// Use when:
//   - each item has two states (on/off, left/right, team A/B) and rules involve two items
//   - rules like "a or b", "not both a and b", "if a then b", "exactly one of a, b"
//     (CSES 1684 Giant Pizza)
//   - binary search on an answer + check "can every item pick a side?"
// Usage: force x_a = f with addOR(a, f, a, f) · 0-based
// Note: recursive over 2 * n nodes: long implication chains need a big stack.

#include <bits/stdc++.h>
using namespace std;

struct Two_SAT {
    int n;
    vector<vector<int>> g, gt;
    vector<bool> vis, res; // res[v] = value of x_v, valid after ok() returns true
    vector<int> comp;
    stack<int> ts;

    Two_SAT(int vars = 0) : n(vars << 1), g(n), gt(n) {}

    void addOR(int a, bool af, int b, bool bf) { // (x_a == af) OR (x_b == bf)
        a += a + (af ^ 1);
        b += b + (bf ^ 1);
        g[a ^ 1].push_back(b);
        g[b ^ 1].push_back(a);
        gt[b].push_back(a ^ 1);
        gt[a].push_back(b ^ 1);
    }
    void addXOR(int a, bool af, int b, bool bf) { // exactly one of (x_a == af), (x_b == bf)
        addOR(a, af, b, bf);
        addOR(a, !af, b, !bf);
    }
    void _add(int a, bool af, int b, bool bf) {
        a += a + (af ^ 1);
        b += b + (bf ^ 1);
        g[a].push_back(b);
        gt[b].push_back(a);
    }
    void add(int a, bool af, int b, bool bf) { // if x_a == af then x_b must be bf
        _add(a, af, b, bf);
        _add(b, !bf, a, !af);
    }

    void dfs1(int u) {
        vis[u] = true;
        for (int v : g[u])
            if (!vis[v]) dfs1(v);
        ts.push(u);
    }
    void dfs2(int u, int c) {
        comp[u] = c;
        for (int v : gt[u])
            if (comp[v] == -1) dfs2(v, c);
    }
    bool ok() { // returns true if all rules can hold; then res[v] = value of x_v
        vis.assign(n, false);
        comp.assign(n, -1);
        for (int i = 0; i < n; ++i)
            if (!vis[i]) dfs1(i);
        int scc = 0;
        while (!ts.empty()) {
            int u = ts.top();
            ts.pop();
            if (comp[u] == -1) dfs2(u, scc++);
        }
        res.assign(n / 2, false);
        for (int i = 0; i < n; i += 2) {
            if (comp[i] == comp[i + 1]) return false;
            res[i / 2] = (comp[i] > comp[i + 1]);
        }
        return true;
    }
};
