// Use when:
//   - "find a shuffle that done twice (k times) gives this arrangement"
//   - does a square root / k-th root of a permutation exist
// Note: 0-based, q^k(x) = q[q[..q[x]]].

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> kth_root(const vector<int> &p, ll k) { // returns q with q^k = p, empty if none
    int n = p.size();
    vector<int> q(n);
    if (k == 0) {
        for (int i = 0; i < n; i++)
            if (p[i] != i) return {};
        iota(q.begin(), q.end(), 0);
        return q;
    }
    vector<vector<vector<int>>> by_len(n + 1);
    vector<bool> vis(n, false);
    for (int i = 0; i < n; i++) {
        if (vis[i]) continue;
        vector<int> c;
        for (int j = i; !vis[j]; j = p[j]) vis[j] = true, c.push_back(j);
        by_len[c.size()].push_back(c);
    }
    for (int len = 1; len <= n; len++) {
        auto &cs = by_len[len];
        if (cs.empty()) continue;
        ll t = 1, rest = k, g;
        while ((g = gcd((ll)len, rest)) != 1) t *= g, rest /= g; // merge t cycles of this length
        if ((ll)cs.size() % t) return {};
        ll m = t * len;
        for (size_t i = 0; i < cs.size(); i += t) {
            vector<int> cyc(m);
            ll step = k % m;
            for (ll x = 0; x < t; x++)
                for (ll y = 0; y < len; y++) cyc[(x + (__int128)y * step) % m] = cs[i + x][y];
            for (ll j = 0; j < m; j++) q[cyc[j]] = cyc[(j + 1) % m];
        }
    }
    return q;
}
// returns true if some q has q^k = p
bool has_kth_root(const vector<int> &p, ll k) { return p.empty() || !kth_root(p, k).empty(); }
