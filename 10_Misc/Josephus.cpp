// Use when:
//   - "who survives" in a counting-out game, n up to 1e18 (Josephus problem)
//   - the m-th person removed, or the whole removal order (CSES 2162, 2163)
// Note: people 1..n, counting starts at person 1, every k-th one still standing leaves (the
//       first one removed is person k).
// Time: josephus O(k log n) (huge n, small k); josephus_linear O(n) (big k)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll josephus_linear(ll n, ll k) { // returns the survivor, O(n)
    ll pos = 0;
    for (ll i = 2; i <= n; i++) pos = (pos + k) % i;
    return pos + 1;
}

ll josephus(ll n, ll k) { // returns the survivor, O(k log n)
    if (k == 1) return n;
    vector<ll> sizes;
    while (n >= k) sizes.push_back(n), n -= n / k;
    ll res = josephus_linear(n, k) - 1; // 0-based for the remaining n < k people
    for (int i = (int)sizes.size() - 1; i >= 0; i--) {
        ll N = sizes[i];
        res -= N % k;
        if (res < 0) res += N;
        else res += res / (k - 1);
    }
    return res + 1;
}

ll josephus_k2(ll n) { // returns the survivor for k = 2, O(log n)
    ll high = 1;
    while (high * 2 <= n) high *= 2;
    return 2 * (n - high) + 1;
}

ll kth_removed(ll n, ll k, ll m) { // returns the m-th person removed (m 1-based)
    m = n - m;
    if (k <= 1) return n - m;
    ll i = m;
    while (i < n) {
        ll r = (i - m + k - 2) / (k - 1);
        if (i + r > n) r = n - i;
        else if (!r) r = 1;
        i += r;
        m = (m + r * k) % i;
    }
    return m + 1;
}

vector<ll> removal_order(ll n, ll k) { // returns all n people in removal order
    vector<int> bit(n + 1, 0);
    for (ll i = 1; i <= n; i++) bit[i] = i & -i; // Fenwick tree of all ones
    int LOG = 1;
    while ((1LL << LOG) <= n) LOG++;
    vector<ll> out;
    ll pos = 0; // 0-based rank of the next start among the alive
    for (ll alive = n; alive > 0; alive--) {
        pos = (pos + k - 1) % alive;
        ll want = pos + 1, idx = 0; // find the want-th alive person
        for (int b = LOG; b >= 0; b--) {
            ll nxt = idx + (1LL << b);
            if (nxt <= n && bit[nxt] < want) idx = nxt, want -= bit[nxt];
        }
        out.push_back(idx + 1);
        for (ll x = idx + 1; x <= n; x += x & -x) bit[x]--;
    }
    return out;
}
