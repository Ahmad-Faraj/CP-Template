// Use when:
//   - "paint [l, r] with colour c", count runs or colours (CF 896C, random data)
//   - a set of disjoint covered segments: "cover [l, r]", "how much is covered"
// Note: 1-based [l, r]. Fast only while assigns keep the number of runs small; adds alone
//       make every query O(n).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Interval_Set {
    ll n;
    map<ll, ll> runs; // run start -> value; runs[n + 1] is a sentinel

    Interval_Set(ll n, ll init = 0) : n(n) {
        runs[1] = init;
        runs[n + 1] = init;
    }

    map<ll, ll>::iterator split(ll pos) { // make a run start exactly at pos (1 <= pos <= n + 1)
        auto it = prev(runs.upper_bound(pos));
        if (it->first == pos) return it;
        return runs.emplace(pos, it->second).first;
    }

    void assign(ll l, ll r, ll v) { // sets a[l..r] = v
        if (l > r) return;
        auto hi = split(r + 1), lo = split(l); // split r + 1 first: split(l) cannot move hi
        runs.erase(lo, hi);
        runs[l] = v;
    }

    void add(ll l, ll r, ll d) { // adds d to a[l..r]
        if (l > r) return;
        auto hi = split(r + 1);
        for (auto it = split(l); it != hi; ++it) it->second += d;
    }

    ll get(ll pos) { return prev(runs.upper_bound(pos))->second; } // returns a[pos]

    template <typename F> void for_each_run(ll l, ll r, F visit) { // visit(from, to, value)
        if (l > r) return;
        for (auto it = prev(runs.upper_bound(l)); it->first <= r; ++it) {
            ll from = max(it->first, l), to = min(next(it)->first - 1, r);
            visit(from, to, it->second);
        }
    }

    ll sum(ll l, ll r) { // returns a[l] + ... + a[r]
        ll s = 0;
        for_each_run(l, r, [&](ll a, ll b, ll v) { s += (b - a + 1) * v; });
        return s;
    }

    ll count(ll l, ll r, ll v) { // #positions in [l, r] holding v
        ll c = 0;
        for_each_run(l, r, [&](ll a, ll b, ll x) { if (x == v) c += b - a + 1; });
        return c;
    }

    ll kth(ll l, ll r, ll k) { // k-th smallest value in [l, r]; requires 1 <= k <= r - l + 1
        vector<pair<ll, ll>> seg; // (value, length)
        for_each_run(l, r, [&](ll a, ll b, ll v) { seg.push_back({v, b - a + 1}); });
        sort(seg.begin(), seg.end());
        for (auto [v, len] : seg) {
            if (k <= len) return v;
            k -= len;
        }
        return LLONG_MAX; // k too large
    }

    int run_count() { return (int)(runs.size()) - 1; } // returns the number of runs of equal values
};
