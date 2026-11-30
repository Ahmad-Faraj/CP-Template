// What: every node v has one next node nxt[v]: the node after k moves (k up to 1e18), the sum of
//       values over those moves, and the fewest moves from u to v.
// Use when:
//   - "planet i teleports to nxt[i]": where after k teleports (CSES 1750)
//   - fewest teleports from u to v, or -1 if never (CSES 1160)
//   - sum of values collected over k moves when each node has one outgoing edge
// Note: 0-based. Memory ~12 n log n bytes (2e5: ~45 MB). sum overflows when k * max|val| >= 9e18.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Binary_Lifting {
    int n, LOG;
    vector<vector<int>> up;
    vector<vector<ll>> sm; // sm[j][v] = sum of val over the 2^j nodes starting at v
    // tail[v] = moves until v reaches a cycle, entering it at entry[v]; cyc[v] = that cycle's id,
    // pos[v] = place on the cycle (cycle nodes only), cyc_len[id] = its length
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
    ll sum_small(int v, ll k) const { // k < 2^LOG
        ll s = 0;
        for (int j = 0; j < LOG; j++)
            if (k >> j & 1) s += sm[j][v], v = up[j][v];
        return s;
    }

    int jump(int v, ll k) const { // returns the node after k moves from v
        if (k <= tail[v]) return jump_small(v, k);
        return jump_small(entry[v], (k - tail[v]) % cyc_len[cyc[v]]);
    }

    ll sum(int v, ll k) const { // returns val summed over the k nodes starting at v
        if (k <= tail[v]) return sum_small(v, k);
        ll rem = k - tail[v], len = cyc_len[cyc[v]];
        return sum_small(v, tail[v]) + rem / len * cyc_sum[cyc[v]] + sum_small(entry[v], rem % len);
    }

    ll reach(int u, int v) const { // returns fewest moves from u to v, -1 if never
        if (cyc[u] != cyc[v]) return -1;
        if (tail[v] == 0) { // v on the cycle
            ll len = cyc_len[cyc[v]];
            return tail[u] + ((pos[v] - pos[entry[u]]) % len + len) % len;
        }
        if (tail[u] < tail[v]) return -1;
        return jump_small(u, tail[u] - tail[v]) == v ? tail[u] - tail[v] : -1;
    }
};
