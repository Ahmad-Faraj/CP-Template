// Use when: how many permutations of n <= ~50 points can be made by composing given ones
// (Rubik-like puzzles), is p reachable.
// Usage: Schreier_Sims G(n, gens); G.contains(p); G.order() (ll, overflows past 9.2e18)
//        G.order_mod(m); level_sizes() multiply to the exact order · p sends i -> p[i]
// Time: all 50! permutations from 2 generators ~1.4 s

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Schreier_Sims {
    using Perm = vector<int>;
    int n;
    vector<vector<int>> lookup; // lookup[i][x] = index in bucket i of the rep sending i -> x
    vector<vector<Perm>> buckets, ibuckets; // coset representatives and their inverses

    static Perm inv(const Perm &p) {
        Perm r(p.size());
        for (int i = 0; i < (int)p.size(); i++) r[p[i]] = i;
        return r;
    }
    static Perm mul(const Perm &a, const Perm &b) { // first a, then b
        Perm r(a.size());
        for (int i = 0; i < (int)a.size(); i++) r[i] = b[a[i]];
        return r;
    }

    // sifts p; returns -1 if p is in the group, else the level where it got stuck (added if add)
    int sift(Perm p, bool add) {
        for (int i = 0; i < n; i++) {
            int res = lookup[i][p[i]];
            if (res == -1) {
                if (add) {
                    buckets[i].push_back(p);
                    ibuckets[i].push_back(inv(p));
                    lookup[i][p[i]] = buckets[i].size() - 1;
                }
                return i;
            }
            p = mul(p, ibuckets[i][res]);
        }
        return -1;
    }

    Schreier_Sims(int n, const vector<Perm> &gens) : n(n) {
        lookup.assign(n, vector<int>(n, -1));
        buckets.resize(n), ibuckets.resize(n);
        Perm id(n);
        iota(id.begin(), id.end(), 0);
        for (int i = 0; i < n; i++) {
            buckets[i].push_back(id), ibuckets[i].push_back(id);
            lookup[i][i] = 0;
        }
        for (auto &g : gens) sift(g, true);
        queue<array<int, 4>> q; // pairs of representatives to multiply: (level, idx) x (level, idx)
        for (int i = 0; i < n; i++)
            for (int j = i; j < n; j++)
                for (int k = 0; k < (int)buckets[i].size(); k++)
                    for (int l = 0; l < (int)buckets[j].size(); l++) q.push({i, k, j, l});
        while (!q.empty()) {
            auto [i, k, j, l] = q.front();
            q.pop();
            int res = sift(mul(buckets[i][k], buckets[j][l]), true);
            if (res == -1) continue;
            int cur = buckets[res].size() - 1;
            for (int a = 0; a < n; a++)
                for (int b = 0; b < (int)buckets[a].size(); b++) {
                    if (a <= res) q.push({a, b, res, cur});
                    if (res <= a) q.push({res, cur, a, b});
                }
        }
    }

    bool contains(const Perm &p) { return sift(p, false) == -1; }
    vector<ll> level_sizes() const {
        vector<ll> s;
        for (auto &b : buckets) s.push_back(b.size());
        return s;
    }
    ll order() const {
        ll r = 1;
        for (auto &b : buckets) r *= (ll)b.size();
        return r;
    }
    ll order_mod(ll m) const {
        ll r = 1 % m;
        for (auto &b : buckets) r = (ll)((__int128)r * (ll)b.size() % m);
        return r;
    }
};
