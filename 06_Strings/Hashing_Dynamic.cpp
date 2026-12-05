// Use when:
//   - a sliding window or deque of characters compared with a target string
//   - build a string char by char and compare it with other strings
// Note: 'a'..'z' only. C strings stop at '\0'; containers hash every element.
//       Fixed bases (31, 313): can be hacked.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Dynamic_Hashing {
    static constexpr ll P[2] = {31, 313}, INV[2] = {129032259, 415335467}; // INV = P^-1 mod M
    static constexpr ll M[2] = {1000000007, 1000000009};

    ll h1 = 0, h2 = 0, len = 0;
    deque<char> hash;

    static ll pw(int k, ll i) { // internal: P[k]^i
        static vector<ll> p[2] = {{1}, {1}};
        while ((ll)p[k].size() <= i) p[k].push_back(p[k].back() * P[k] % M[k]);
        return p[k][i];
    }
    static ll get(char c) { return c - 'a' + 1; } // internal: letter value

    Dynamic_Hashing() {}
    Dynamic_Hashing(const char *s) { // C string, excluding its terminating '\0'
        for (; *s; ++s) push_back(*s);
    }
    Dynamic_Hashing(char *s) : Dynamic_Hashing(static_cast<const char *>(s)) {}
    template <typename T> Dynamic_Hashing(const T &v) { // a string or any char container
        for (char c : v) push_back(c);
    }

    void push_back(char c) { // append c at the end
        len++, hash.push_back(c);
        h1 = (h1 * P[0] + get(c)) % M[0];
        h2 = (h2 * P[1] + get(c)) % M[1];
    }

    void pop_back() { // remove the last char (no-op if empty)
        if (len == 0) return;
        ll c = get(hash.back());
        h1 = (h1 - c + M[0]) % M[0] * INV[0] % M[0];
        h2 = (h2 - c + M[1]) % M[1] * INV[1] % M[1];
        len--, hash.pop_back();
    }

    void push_front(char c) { // put c in front
        hash.push_front(c);
        h1 = (h1 + get(c) * pw(0, len)) % M[0];
        h2 = (h2 + get(c) * pw(1, len)) % M[1];
        len++;
    }

    void pop_front() { // remove the first char (no-op if empty)
        if (len == 0) return;
        len--;
        ll c = get(hash.front());
        h1 = (h1 - c * pw(0, len) % M[0] + M[0]) % M[0];
        h2 = (h2 - c * pw(1, len) % M[1] + M[1]) % M[1];
        hash.pop_front();
    }

    pair<ll, ll> get_Hash() const { return {h1, h2}; } // hash of the current string

    // returns the hash of prefix's string followed by suffix's string
    static pair<ll, ll> merge(const Dynamic_Hashing &prefix, const Dynamic_Hashing &suffix) {
        return {(prefix.h1 * pw(0, suffix.len) + suffix.h1) % M[0],
                (prefix.h2 * pw(1, suffix.len) + suffix.h2) % M[1]};
    }
};
