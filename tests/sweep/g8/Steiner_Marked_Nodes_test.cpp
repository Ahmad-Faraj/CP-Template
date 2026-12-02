#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "03_Trees/Steiner_Marked_Nodes.cpp"
mt19937 rng(11);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 10), root = rnd(1, n);
        Steiner_Marked_Nodes S(n);
        vector<tuple<int, int, ll>> E;
        for (int v = 2; v <= n; v++) {
            int u = rnd(1, v - 1);
            ll w = rnd(1, 9);
            S.add_edge(u, v, w), E.push_back({u, v, w});
        }
        S.build(root);
        vector<int> mk(n + 1, 0);
        for (int q = 0; q < 30; q++) {
            int v = rnd(1, n);
            S.toggle(v), mk[v] ^= 1;
            ll L = 0, C = 0, tot = accumulate(mk.begin(), mk.end(), 0LL);
            for (auto [u, x, w] : E) { // edge kept iff marked nodes on both sides
                vector<int> vis(n + 1, 0), st = {x};
                vis[u] = vis[x] = 1;
                ll cnt = 0;
                while (!st.empty()) {
                    int a = st.back();
                    st.pop_back(), cnt += mk[a];
                    for (auto [p, r, w2] : E) {
                        if (p == a && !vis[r]) vis[r] = 1, st.push_back(r);
                        if (r == a && !vis[p]) vis[p] = 1, st.push_back(p);
                    }
                }
                if (cnt > 0 && cnt < tot) L += w, C++;
            }
            assert(S.length() == L && S.edges() == C && S.marked(v) == (bool)mk[v]);
        }
    }
    puts("Steiner_Marked_Nodes OK");
}
