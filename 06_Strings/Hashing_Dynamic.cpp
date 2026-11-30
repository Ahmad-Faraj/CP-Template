// Use when: hash a string while pushing / popping at both ends (deque window, build char by char).
// Usage: Dynamic_Hashing h("abc"); h.get_Hash() = pair to compare; merge(a, b) = hash of a + b
// Note: 'a'..'z' only. Fixed bases (31, 313): can be hacked.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Dynamic_Hashing {
    static constexpr ll P[2] = {31, 313}, INV[2] = {129032259, 415335467}; // INV = P^-1 mod M
    static constexpr ll M[2] = {1000000007, 1000000009};

    ll h1 = 0, h2 = 0, len = 0;
    deque<char> hash;

    static ll pw(int k, ll i) {
        static vector<ll> p[2] = {{1}, {1}};
        while ((ll)p[k].size() <= i) p[k].push_back(p[k].back() * P[k] % M[k]);
        return p[k][i];
    }
    static ll get(char c) { return c - 'a' + 1; }

    Dynamic_Hashing() {}
    template <typename T> Dynamic_Hashing(const T &v) { // a string or any char container
        for (char c : v) push_back(c);
    }

    void push_back(char c) {
        len++, hash.push_back(c);
        h1 = (h1 * P[0] + get(c)) % M[0];
        h2 = (h2 * P[1] + get(c)) % M[1];
    }

    void pop_back() {
        if (len == 0) return;
        ll c = get(hash.back());
        h1 = (h1 - c + M[0]) % M[0] * INV[0] % M[0];
        h2 = (h2 - c + M[1]) % M[1] * INV[1] % M[1];
        len--, hash.pop_back();
    }

    void push_front(char c) {
        hash.push_front(c);
        h1 = (h1 + get(c) * pw(0, len)) % M[0];
        h2 = (h2 + get(c) * pw(1, len)) % M[1];
        len++;
    }

    void pop_front() {
        if (len == 0) return;
        len--;
        ll c = get(hash.front());
        h1 = (h1 - c * pw(0, len) % M[0] + M[0]) % M[0];
        h2 = (h2 - c * pw(1, len) % M[1] + M[1]) % M[1];
        hash.pop_front();
    }

    pair<ll, ll> get_Hash() const { return {h1, h2}; }

    static pair<ll, ll> merge(const Dynamic_Hashing &prefix, const Dynamic_Hashing &suffix) {
        return {(prefix.h1 * pw(0, suffix.len) + suffix.h1) % M[0],
                (prefix.h2 * pw(1, suffix.len) + suffix.h2) % M[1]};
    }
};
