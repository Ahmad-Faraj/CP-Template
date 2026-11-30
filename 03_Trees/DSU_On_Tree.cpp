// What: for every node u, one statistic of the colours in u's subtree (here: how many distinct
//       colours), O(n log n) total.
// Use when:
//   - for each subtree: number of distinct colours, how many nodes have colour c
//   - for each subtree: sum of the most frequent colours (CF 600E)
// Usage: other statistic: edit add() and the line ans[u] = cur
// Note: 1-based. Colours index cnt directly - compress big ones. Recursive: big stack for a 2e5
//       path.

#include <bits/stdc++.h>
using namespace std;

struct DSU_On_Tree {
    int n, cur = 0; // cur = the statistic over the nodes counted now; here, distinct colours
    vector<vector<int>> g;
    vector<int> col, sz, cnt, ans;
    vector<char> big;

    DSU_On_Tree(int n) : n(n), g(n + 1), col(n + 1), sz(n + 1), ans(n + 1), big(n + 1) {}

    void add_edge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void dfs(int u, int p) { // internal: subtree sizes
        sz[u] = 1;
        for (auto v : g[u]) {
            if (v == p) continue;
            dfs(v, u);
            sz[u] += sz[v];
        }
    }

    void add(int u, int p, int x) { // fold u's subtree in (x=1) / out (x=-1), skip the kept child
        if (x == 1) {
            if (cnt[col[u]]++ == 0) cur++;
        } else {
            if (--cnt[col[u]] == 0) cur--;
        }
        for (auto v : g[u]) {
            if (v == p || big[v]) continue;
            add(v, u, x);
        }
    }

    void dsu(int u, int p, bool keep) { // internal
        int bigchild = -1, mx = -1;
        for (auto v : g[u]) {
            if (v == p) continue;
            if (sz[v] > mx) mx = sz[v], bigchild = v;
        }
        for (auto v : g[u]) {
            if (v == p || v == bigchild) continue;
            dsu(v, u, 0);
        }
        if (bigchild != -1) dsu(bigchild, u, 1), big[bigchild] = 1;
        add(u, p, 1);
        ans[u] = cur; // <- record the answer for u's subtree here
        if (bigchild != -1) big[bigchild] = 0;
        if (keep == 0) add(u, p, -1);
    }

    vector<int> run(int root = 1) { // ans[u] for every u in root's tree
        cnt.assign(*max_element(col.begin(), col.end()) + 1, 0);
        cur = 0;
        dfs(root, 0);
        dsu(root, 0, 1);
        return ans;
    }
};
