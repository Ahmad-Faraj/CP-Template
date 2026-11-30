// Use when: random numbers, shuffles, an unordered_map safe from anti-hash tests.
// Usage: rand_int(l, r) inclusive; rand_real(l, r) is [l, r); shuffle_vec(v); rng()
//        unordered_map<ll, int, Splitmix_Hash> (pairs too); gp_hash_table<ll, int, Splitmix_Hash>
// Note: reproducible stress tests: rng.seed(atoi(argv[1])).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

ll rand_int(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); }
double rand_real(double l, double r) { return uniform_real_distribution<double>(l, r)(rng); }
template <class T> void shuffle_vec(vector<T> &v) { shuffle(v.begin(), v.end(), rng); }

struct Splitmix_Hash {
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
