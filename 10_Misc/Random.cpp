// Use when:
//   - random numbers for generators, randomized algorithms, stress tests
//   - unordered_map / gp_hash_table with ll or pair keys that would get blown up by hacks
// Usage: unordered_map<ll, int, Splitmix_Hash> m (pair keys too)
// Note: reproducible stress tests: rng.seed(atoi(argv[1])).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// returns a uniform integer in [l, r]
ll rand_int(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }
// returns a uniform real in [l, r)
double rand_real(double l, double r) { return uniform_real_distribution<double>(l, r)(rng); }
// shuffles v in place
template <class T> void shuffle_vec(vector<T> &v) { shuffle(v.begin(), v.end(), rng); }

struct Splitmix_Hash { // hash for ll and pair keys, random per run
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    static uint64_t seed() {
        static const uint64_t s = chrono::steady_clock::now().time_since_epoch().count();
        return s;
    }
    size_t operator()(uint64_t x) const { return splitmix64(x + seed()); }
    template <class A, class B> size_t operator()(const pair<A, B> &p) const {
        return splitmix64(splitmix64((uint64_t)p.first + seed()) ^ (uint64_t)p.second);
    }
};
