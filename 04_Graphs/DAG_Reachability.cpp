// Use when: "count nodes reachable from each node" (CSES 2138), "q queries: can u reach v"
//           (CSES 2143), n ~ 5e4 (not a DAG: condense SCCs first)
// Usage: g.is_dag(); c = g.count_reachable() (u counts itself); a = g.answer({{u, v}, ...})
//        1-based; answers in query order
// Time: O((n + m) * n / 64) per call

#include <bits/stdc++.h>
using namespace std;

struct DAG_Reachability {
    using u64 = unsigned long long;
    int n;
    vector<pair<int, int>> es;
    vector<int> topo, st, to; // CSR adjacency: out-edges of u are to[st[u] .. st[u + 1])

    DAG_Reachability(int n) : n(n) {}
    void add_edge(int u, int v) { es.push_back({u, v}), topo.clear(); }

    bool is_dag() {
        if ((int)topo.size() == n) return true;
        st.assign(n + 2, 0), to.assign(es.size(), 0);
        vector<int> indeg(n + 1, 0);
        for (auto [u, v] : es) st[u + 1]++, indeg[v]++;
        for (int i = 1; i <= n + 1; i++) st[i] += st[i - 1];
        vector<int> pos(st.begin(), st.end());
        for (auto [u, v] : es) to[pos[u]++] = v;
        topo.clear();
        for (int v = 1; v <= n; v++)
            if (!indeg[v]) topo.push_back(v);
        for (size_t h = 0; h < topo.size(); h++) {
            int u = topo[h];
            for (int i = st[u]; i < st[u + 1]; i++)
                if (--indeg[to[i]] == 0) topo.push_back(to[i]);
        }
        return (int)topo.size() == n;
    }

    // for targets in [lo, lo + 64): mask[u] bit j = u reaches lo + j
    void chunk(int lo, vector<u64> &mask) {
        fill(mask.begin(), mask.end(), 0);
        for (int j = 0; j < 64 && lo + j <= n; j++) mask[lo + j] |= 1ULL << j;
        for (int k = n - 1; k >= 0; k--) {
            int u = topo[k];
            u64 m = mask[u];
            for (int i = st[u]; i < st[u + 1]; i++) m |= mask[to[i]];
            mask[u] = m;
        }
    }

    vector<int> count_reachable() {
        assert(is_dag());
        vector<int> c(n + 1, 0);
        vector<u64> mask(n + 1);
        for (int lo = 1; lo <= n; lo += 64) {
            chunk(lo, mask);
            for (int u = 1; u <= n; u++) c[u] += __builtin_popcountll(mask[u]);
        }
        return c;
    }

    vector<char> answer(const vector<pair<int, int>> &qs) {
        assert(is_dag());
        vector<char> res(qs.size(), 0);
        vector<vector<int>> by((n + 63) / 64 + 1);
        for (int i = 0; i < (int)qs.size(); i++) by[(qs[i].second - 1) / 64].push_back(i);
        vector<u64> mask(n + 1);
        for (int b = 0; b < (int)by.size(); b++) {
            if (by[b].empty()) continue;
            int lo = b * 64 + 1;
            chunk(lo, mask);
            for (int i : by[b]) res[i] = mask[qs[i].first] >> (qs[i].second - lo) & 1;
        }
        return res;
    }
};
