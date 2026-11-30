// Use when:
//   - smallest period / all periods of s (CSES 1733)
//   - is s = t repeated k times; number of distinct rotations
//   - for each prefix, the largest k with prefix = t repeated k times (POJ 1961)
// Note: 0-based i, needs n >= 1.

#include <bits/stdc++.h>
using namespace std;

struct String_Period_Tools {
    int n;
    vector<int> pi; // pi[i] = longest proper border of s[0..i]

    template <class S> String_Period_Tools(const S &s) : n((int)s.size()), pi(s.size(), 0) {
        for (int i = 1; i < n; i++) {
            int k = pi[i - 1];
            while (k > 0 && !(s[i] == s[k])) k = pi[k - 1];
            if (s[i] == s[k]) k++;
            pi[i] = k;
        }
    }

    vector<int> periods() { // all p in [1, n] with s[i] == s[i + p], increasing
        vector<int> res;
        for (int b = pi[n - 1]; b > 0; b = pi[b - 1]) res.push_back(n - b);
        res.push_back(n);
        return res;
    }
    int min_period() { return n - pi[n - 1]; } // smallest period (may not divide n)
    int prefix_period(int i) { return i + 1 - pi[i]; } // smallest period of s[0..i]
    int prefix_power(int i) { // largest k with s[0..i] = t repeated k times
        int p = prefix_period(i);
        return (i + 1) % p == 0 ? (i + 1) / p : 1;
    }
    int root() { int p = min_period(); return n % p == 0 ? p : n; } // shortest t, s = t^k
    bool is_repeated(int k) { return k >= 1 && (n / root()) % k == 0; } // s = t^k for a t
    int distinct_rotations() { return root(); } // number of different rotations
};

// returns {value, length} for each block of equal neighbours
template <class S> vector<pair<typename S::value_type, int>> run_length(const S &s) {
    vector<pair<typename S::value_type, int>> res;
    for (auto &c : s) {
        if (!res.empty() && res.back().first == c) res.back().second++;
        else res.push_back({c, 1});
    }
    return res;
}
