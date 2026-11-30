// Use when:
//   - "in how many ways can n be split into parts", any part sizes, order does not matter
//   - n identical balls into identical boxes (empty boxes allowed, any number of boxes)
//   - n up to ~5e5 (O(n sqrt n)), any mod m >= 1

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> partitions(int n, ll mod) {
    vector<ll> p(n + 1, 0);
    vector<pair<int, ll>> gp;
    for (ll k = 1; k * (3 * k - 1) / 2 <= n; k++) {
        gp.push_back({k % 2 ? 1 : -1, k * (3 * k - 1) / 2});
        gp.push_back({k % 2 ? 1 : -1, k * (3 * k + 1) / 2});
    }
    p[0] = 1 % mod;
    for (int i = 1; i <= n; i++) {
        ll s = 0;
        for (auto [sign, g] : gp) {
            if (g > i) break;
            s += sign > 0 ? p[i - g] : mod - p[i - g];
            if (s >= mod) s -= mod;
        }
        p[i] = s;
    }
    return p;
}
