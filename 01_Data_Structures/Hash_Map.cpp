// Use when:
//   - map<ll, int> or unordered_map is too slow (counting, memo by key)
//   - Codeforces hacks with anti-hash tests that blow up plain unordered_map
// Usage: Fast_Map / Fast_Set are fastest; Safe_Map / Safe_Set keep the unordered_map API

#include <bits/stdc++.h>
#pragma push_macro("int") // pb_ds breaks under #define int long long, so lift it while including
#undef int
#include <ext/pb_ds/assoc_container.hpp>
#pragma pop_macro("int")
using namespace std;
using namespace __gnu_pbds;
using ll = long long;

struct Custom_Hash { // internal: randomised hash for integers and pairs
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    static uint64_t seed() {
        static const uint64_t S = chrono::steady_clock::now().time_since_epoch().count();
        return S;
    }
    size_t operator()(uint64_t x) const { return splitmix64(x + seed()); }
    template <typename A, typename B> size_t operator()(const pair<A, B> &p) const {
        return splitmix64(splitmix64(uint64_t(p.first) + seed()) ^ uint64_t(p.second));
    }
};

template <typename K, typename V> using Fast_Map = gp_hash_table<K, V, Custom_Hash>;
template <typename K> using Fast_Set = gp_hash_table<K, null_type, Custom_Hash>;
template <typename K, typename V> using Safe_Map = unordered_map<K, V, Custom_Hash>;
template <typename K> using Safe_Set = unordered_set<K, Custom_Hash>;

template <typename M> void tune(M &m, size_t expected) { // for Safe_Map / Safe_Set only
    m.reserve(expected);
    m.max_load_factor(0.25);
}
