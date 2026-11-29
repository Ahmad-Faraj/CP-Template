// Binary Lifting: functional graph (every node has one successor): k-th successor for huge k,
//                 first time u reaches v, cycle structure, and sums of values along k steps.
// Use when: "teleporter / planet i sends you to t_i", "where are you after k (<= 1e18) moves",
//           "fewest moves from a to b", "permutation applied k times", tail + cycle questions.
// Usage: Binary_Lifting f(nxt, val);   // nxt[v] = successor of v; val optional (default all 0)
//        f.jump(v, k);                // node after k moves from v
//        f.reach(u, v);               // min k >= 0 with jump(u, k) == v, or -1
//        f.sum(v, k);                 // val of the k nodes v, nxt[v], ..., jump(v, k - 1)
//        f.tail[v]  : moves until v first stands on a cycle (0 if v is on a cycle)
//        f.entry[v] : the first cycle node reached;  f.cyc[v] : cycle id (same for its whole tree)
//        f.cyc_len[id], f.cyc_sum[id] : length and val sum of cycle id;  f.pos[v] : index on cycle
// Handles: self loops, many components, k = 0, k up to 1e18 (uses the cycle, not 60 tables).
// Time: build O(n log n) | jump, sum, reach O(log n)
// Indexing: any; nodes are 0..nxt.size()-1 (for 1-based pass nxt[0] = 0)
// Note: sum overflows when k * max|val| >= 9e18. pos[v] is only meaningful on cycle nodes.
//       Memory ~12 * n * log n bytes (n = 2e5: ~45 MB); drop sm if sums are not needed.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Binary_Lifting {
    int n, LOG;
    vector<vector<int>> up;
    vector<vector<ll>> sm; // sm[j][v] = sum of val over the 2^j nodes starting at v
    vector<int> tail, entry, cyc, pos, cyc_len;
    vector<ll> cyc_sum;

    Binary_Lifting(const vector<int> &nxt, vector<ll> val = {}) : n(nxt.size()) {
        if (val.empty()) val.assign(n, 0);
        LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        up.assign(LOG, vector<int>(n));
        sm.assign(LOG, vector<ll>(n));
        for (int v = 0; v < n; v++) up[0][v] = nxt[v], sm[0][v] = val[v];
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) {
                up[j][v] = up[j - 1][up[j - 1][v]];
                sm[j][v] = sm[j - 1][v] + sm[j - 1][up[j - 1][v]];
            }
        tail.assign(n, 0), entry.assign(n, -1), cyc.assign(n, -1), pos.assign(n, -1);
        vector<int> state(n, 0), idx(n, -1), path;
        for (int s = 0; s < n; s++) {
            if (state[s]) continue;
            path.clear();
            int u = s;
            while (state[u] == 0) state[u] = 1, idx[u] = path.size(), path.push_back(u), u = nxt[u];
            if (state[u] == 1) { // new cycle: path[idx[u]..]
                int id = cyc_len.size(), start = idx[u];
                cyc_len.push_back(path.size() - start), cyc_sum.push_back(0);
                for (int i = start; i < (int)path.size(); i++) {
                    int w = path[i];
                    pos[w] = i - start, cyc[w] = id, entry[w] = w, tail[w] = 0, state[w] = 2;
                    cyc_sum[id] += val[w];
                }
                path.resize(start);
            }
            for (int i = (int)path.size() - 1; i >= 0; i--) {
                int w = path[i], x = nxt[w];
                tail[w] = tail[x] + 1, entry[w] = entry[x], cyc[w] = cyc[x], state[w] = 2;
            }
        }
    }

    int jump_small(int v, ll k) const { // k < 2^LOG
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) v = up[j][v];
        return v;
    }
    ll sum_small(int v, ll k) const {
        ll s = 0;
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) s += sm[j][v], v = up[j][v];
        return s;
    }

    int jump(int v, ll k) const {
        if (k <= tail[v]) return jump_small(v, k);
        return jump_small(entry[v], (k - tail[v]) % cyc_len[cyc[v]]);
    }

    ll sum(int v, ll k) const {
        if (k <= tail[v]) return sum_small(v, k);
        ll rem = k - tail[v], len = cyc_len[cyc[v]];
        return sum_small(v, tail[v]) + rem / len * cyc_sum[cyc[v]] + sum_small(entry[v], rem % len);
    }

    ll reach(int u, int v) const {
        if (cyc[u] != cyc[v]) return -1;
        if (tail[v] == 0) { // v on the cycle
            ll len = cyc_len[cyc[v]];
            return tail[u] + ((pos[v] - pos[entry[u]]) % len + len) % len;
        }
        if (tail[u] < tail[v]) return -1;
        return jump_small(u, tail[u] - tail[v]) == v ? tail[u] - tail[v] : -1;
    }
};
