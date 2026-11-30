// Use when: do a[0..x] and b[0..y] hold the same SET of values (counts and order ignored).
// Usage: XorHashing h; auto pa = h.prefix(a), pb = h.prefix(b); same set iff pa[x] == pb[y]
// Note: use ONE XorHashing object for all arrays. prefix ~0.6 s per 1e6.

#include <bits/stdc++.h>
using namespace std;

struct XorHashing {
    map<long long, unsigned long long> tag;
    mt19937_64 gen{(unsigned long long)chrono::steady_clock::now().time_since_epoch().count()};

    unsigned long long tag_of(long long v) {
        auto it = tag.find(v);
        if (it != tag.end()) return it->second;
        return tag[v] = gen();
    }

    // pref[i] = XOR of the tags of the DISTINCT values in a[0..i]
    template <class T> vector<unsigned long long> prefix(const vector<T> &a) {
        set<long long> seen;
        vector<unsigned long long> pref(a.size(), 0);
        for (int i = 0; i < (int)a.size(); i++) {
            if (seen.insert(a[i]).second) pref[i] = tag_of(a[i]);
            if (i > 0) pref[i] ^= pref[i - 1];
        }
        return pref;
    }
};
