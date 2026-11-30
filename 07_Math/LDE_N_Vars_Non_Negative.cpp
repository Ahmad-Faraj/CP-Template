// Use when:
//   - "can you pay exactly k with coins a" for k up to 1e18
//   - count reachable sums / stairs heights / building heights in a range
//   - largest unreachable k (Frobenius number) = max(t.d) - min(a), if gcd of all a[i] is 1
// Note: every a[i] > 0; min(a) <= ~1e6 (table size). Build O(min(a) n log(min a)).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct LDE {
    static constexpr ll inf = LLONG_MAX;
    int n, x;
    vector<ll> d; // d[i] = smallest reachable k with k % min(a) == i (inf if none)
    LDE() {}
    template <class T> LDE(const vector<T> &a) {
        n = a.size();
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
        x = *min_element(a.begin(), a.end());
        assert(x > 0);
        d.assign(x, inf);
        d[0] = 0;
        q.push({0, 0});
        while (!q.empty()) {
            auto [val, u] = q.top();
            q.pop();
            if (d[u] != val) continue;
            for (int i = 0; i < n; ++i) {
                ll tmp = val + a[i];
                int v = tmp % x;
                if (d[v] > tmp) {
                    d[v] = tmp;
                    q.push({tmp, v});
                }
            }
        }
    }
    bool can(ll k) { return k >= 0 && d[k % x] <= k; }
    ll count(ll l, ll r) { // number of reachable k with l <= k <= r
        ll ans = 0;
        for (int i = 0; i < x; i++) {
            ans += d[i] <= r ? (r - d[i]) / x + 1 : 0;
            ans -= d[i] <= l - 1 ? (l - 1 - d[i]) / x + 1 : 0;
        }
        return ans;
    }
};
