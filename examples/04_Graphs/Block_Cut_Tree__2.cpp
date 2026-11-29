// Example: Block_Cut_Tree - CSES 1705 "Forbidden Cities" (https://cses.fi/problemset/task/1705)
// Task: q queries a b c: can you travel from city a to city b without visiting city c?
// Uses: Block_Cut_Tree B(n), add_edge(u, v), build(), tree, is_cut[]
// Verified: PENDING cses 1705
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../04_Graphs/Block_Cut_Tree.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

void solve() {
    int n, m, q;
    cin >> n >> m >> q;
    Block_Cut_Tree B(n);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        B.add_edge(a, b);
    }
    B.build();
    // c blocks a -> b iff c is a cut vertex on the tree path a..b (the graph is connected)
    int N = B.tree.size(), timer = 0;
    vector<int> tin(N), tout(N), vis(N);
    vector<vector<int>> kids(N); // children in increasing tin order
    vector<pair<int, int>> st{{1, 0}};
    vis[1] = 1, tin[1] = timer++;
    while (!st.empty()) { // iterative dfs: the tree has up to 2n nodes
        auto &[u, i] = st.back();
        if (i < (int)B.tree[u].size()) {
            int v = B.tree[u][i++];
            if (vis[v]) continue;
            vis[v] = 1, tin[v] = timer++;
            kids[u].push_back(v);
            st.push_back({v, 0});
        } else tout[u] = timer, st.pop_back();
    }
    auto anc = [&](int u, int v) { return tin[u] <= tin[v] && tout[v] <= tout[u]; };
    auto child_toward = [&](int u, int v) { // the child of u whose subtree holds v
        auto it = upper_bound(all(kids[u]), v, [&](int x, int y) { return tin[x] < tin[y]; });
        return *prev(it);
    };
    while (q--) {
        int a, b, c;
        cin >> a >> b >> c;
        bool blocked;
        if (a == c || b == c) blocked = true;
        else if (!B.is_cut[c]) blocked = false;
        else if (anc(c, a) && anc(c, b)) blocked = child_toward(c, a) != child_toward(c, b);
        else blocked = anc(c, a) || anc(c, b);
        cout << (blocked ? "NO" : "YES") << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
