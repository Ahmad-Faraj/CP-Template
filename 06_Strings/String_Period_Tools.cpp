// Use when: smallest period, is s = t^k, period of every prefix (POJ 1961), distinct rotations.
// Usage: String_Period_Tools P(s) (n >= 1); periods() = all p in [1, n] with s[i] == s[i + p]
//        root() = smallest d with s = s[0..d)^(n/d); prefix_period(i), prefix_power(i) on s[0..i]
//        is_repeated(k); distinct_rotations(); run_length(s) = {char, length}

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
