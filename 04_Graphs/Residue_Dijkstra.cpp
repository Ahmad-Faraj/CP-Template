// Use when:
//   - "which totals can be paid with coins c_1..c_n (unlimited)?", totals up to 1e18
//   - "how many x in [0, X] are reachable as sum of c_i x_i", "largest unreachable total"
//   - "floor heights reachable with jumps of a, b, c" (classic: smallest coin as modulus)
// Usage: Residue_Dijkstra R(coins); R.reachable(x); R.count(X); R.largest_unreachable();
// Note: coins > 0, smallest coin m ~ 1e5..1e6 (nodes = m, edges = m * n).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Residue_Dijkstra {
    static constexpr ll INF = LLONG_MAX / 4;
    ll m;
    vector<ll> dist; // dist[r] = smallest reachable total with total % m == r

    Residue_Dijkstra(vector<ll> c) {
        m = *min_element(c.begin(), c.end());
        dist.assign(m, INF), dist[0] = 0;
        priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, greater<>> pq;
        pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, r] = pq.top();
            pq.pop();
            if (d != dist[r]) continue;
            for (ll x : c) {
                ll nr = (r + x) % m;
                if (d + x < dist[nr]) dist[nr] = d + x, pq.push({dist[nr], nr});
            }
        }
    }
    bool reachable(ll x) const { return x >= 0 && dist[x % m] <= x; }
    ll count(ll X) const { // reachable totals in [0, X]
        ll s = 0;
        for (ll r = 0; r < m; r++)
            if (dist[r] <= X) s += (X - dist[r]) / m + 1;
        return s;
    }
    ll largest_unreachable() const { // -1 if all >= 0 reachable, INF if infinitely many
        ll mx = *max_element(dist.begin(), dist.end());
        return mx >= INF ? INF : mx - m;
    }
};
