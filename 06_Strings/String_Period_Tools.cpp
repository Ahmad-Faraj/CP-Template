// String Period Tools: periods and repetition structure of a string from its prefix function:
// all periods, minimal period of every prefix, "is s = t^k", distinct cyclic shifts, run-length.
// Use when: "smallest period", "is s some string repeated k times", "largest k with s = t^k",
//           "for each prefix, is it a power / how many times repeated" (POJ 1961 Period),
//           "number of distinct rotations", "compress runs of equal letters".
// Usage: String_Period_Tools P(s);
//        P.periods();               // all p in [1, n] with s[i] == s[i + p], increasing (incl. n)
//        P.min_period();            // smallest period (n - longest border)
//        P.prefix_period(i);        // smallest period of the prefix s[0..i]
//        P.root();                  // smallest d with s = (s[0..d))^(n / d), d divides n
//        P.prefix_power(i);         // largest k with s[0..i] = t^k
//        P.is_repeated(k);          // s = t^k for some t (k >= 1)
//        P.distinct_rotations();    // number of distinct cyclic shifts (= root())
//        auto runs = run_length(s);  // vector<pair<char, int>> {char, length}
// Handles: n = 1, all-equal strings, k not dividing n (false), n = 0 for run_length.
// Time: build O(n) | periods O(n) | everything else O(1)
// Indexing: 0-based prefix ends i (prefix s[0..i] has length i + 1).
// Note: needs n >= 1 for String_Period_Tools.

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

    vector<int> periods() {
        vector<int> res;
        for (int b = pi[n - 1]; b > 0; b = pi[b - 1]) res.push_back(n - b);
        res.push_back(n);
        return res;
    }
    int min_period() { return n - pi[n - 1]; }
    int prefix_period(int i) { return i + 1 - pi[i]; }
    int prefix_power(int i) {
        int p = prefix_period(i);
        return (i + 1) % p == 0 ? (i + 1) / p : 1;
    }
    int root() { int p = min_period(); return n % p == 0 ? p : n; }
    bool is_repeated(int k) { return k >= 1 && (n / root()) % k == 0; }
    int distinct_rotations() { return root(); }
};

template <class S> vector<pair<typename S::value_type, int>> run_length(const S &s) {
    vector<pair<typename S::value_type, int>> res;
    for (auto &c : s) {
        if (!res.empty() && res.back().first == c) res.back().second++;
        else res.push_back({c, 1});
    }
    return res;
}
