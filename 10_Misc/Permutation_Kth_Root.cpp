// Permutation Kth Root: find a permutation q with q^k = p (q applied k times), or report none.
// Use when: "which shuffle, done k times, gives this order", "square root of a permutation"
// (k = 2), "find q such that q(q(x)) = p(x)", does a k-th root exist.
// Usage: vector<int> q = kth_root(p, k);   // empty if no root exists (and p is non-empty)
//        bool ok = has_kth_root(p, k);
// Handles: k = 0 (root exists only if p is the identity; returns identity), k = 1, huge k
//          (up to 1e18), fixed points, many equal-length cycles.
// Time: O(n log n)
// Indexing: 0-based, p is a permutation of 0..n-1; q^k(x) = q[q[..q[x]..]] (k times)
// Note: a k-th root exists iff for every length L the number of L-cycles is divisible by t(L),
//       where t(L) is the largest divisor of k built only from primes dividing L.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> kth_root(const vector<int> &p, ll k) {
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
bool has_kth_root(const vector<int> &p, ll k) { return p.empty() || !kth_root(p, k).empty(); }
