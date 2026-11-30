// Use when:
//   - updates t[i] = c mixed with "count / list occurrences of p in t[l..r]", n, |p| ~1e5
//   - a pattern with '?' jokers in a text
// Note: N > |t|, 0-based. Keep it static: memory 16 N bytes. Chars 0..127.
// Time: each query O(|p| N / 64)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <int N> struct Bitset_Matching {
    static constexpr char WILD = '?'; // EDIT
    bitset<N> bs[128];
    string t;

    void init(const string &s) { // t = s, needs |s| < N
        assert((int)s.size() < N);
        for (auto &b : bs) b.reset();
        t = s;
        for (int i = 0; i < (int)t.size(); i++) bs[(unsigned char)t[i] & 127][i] = 1;
    }
    void update(int i, char c) { // t[i] = c
        bs[(unsigned char)t[i] & 127][i] = 0;
        t[i] = c;
        bs[(unsigned char)c & 127][i] = 1;
    }
    bitset<N> match(const string &p) const { // bit i = p occurs starting at i
        bitset<N> oc;
        int n = t.size(), m = p.size();
        if (m > n) return oc;
        oc.set();
        oc >>= N - (n - m + 1); // only starts 0..n-m
        for (int i = 0; i < m; i++)
            if (p[i] != WILD) oc &= bs[(unsigned char)p[i] & 127] >> i;
        return oc;
    }
    int count(const string &p) const { return match(p).count(); } // occurrences of p
    vector<int> positions(const string &p) const { // starts of p, increasing
        bitset<N> oc = match(p);
        vector<int> res;
        for (int i = oc._Find_first(); i < N; i = oc._Find_next(i)) res.push_back(i);
        return res;
    }
    int count_in(const string &p, int l, int r) const { // occurrences inside t[l..r]
        int m = p.size();
        if (r - l + 1 < m) return 0;
        bitset<N> oc = match(p);
        return (oc >> l).count() - (oc >> (r - m + 2)).count(); // starts in [l, r - m + 1]
    }
};
