// Bitset Matching: all occurrences of a pattern in a text with bitsets; '?' in the pattern matches
// any char, and the text supports point updates between queries.
// Use when: "change t[i] to c, then how many times does p occur in t[l..r]", many short-ish
// patterns with wildcards, n, total |p| up to ~1e5 (O(n |p| / 64) per query is fast enough).
// Usage: static Bitset_Matching<100005> bm;  bm.init(t);   // N > |t|; static/global: it is big
//        bm.update(i, c);                     // t[i] = c
//        auto oc = bm.match(p);               // bitset: oc[i] = 1 iff p occurs starting at i
//        bm.count(p); bm.positions(p);        // number / sorted list of start positions
//        bm.count_in(p, l, r);                // occurrences lying fully inside t[l..r]
// Handles: '?' anywhere in p (all-'?' too), |p| > |t| (0), overlapping matches,
//          empty p (matches at every start 0..|t|).
// Time: match O(|p| * N / 64) | update O(1) | positions O(N / 64 + occ)
// Indexing: 0-based, l <= r inclusive
// Note: chars must be 0..127 (ASCII). Memory 128 * N / 8 bytes (N = 1e6 -> 16 MB).
//       EDIT WILD if the wildcard is not '?'.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <int N> struct Bitset_Matching {
    static constexpr char WILD = '?'; // EDIT
    bitset<N> bs[128];
    string t;

    void init(const string &s) {
        assert((int)s.size() < N);
        for (auto &b : bs) b.reset();
        t = s;
        for (int i = 0; i < (int)t.size(); i++) bs[(unsigned char)t[i] & 127][i] = 1;
    }
    void update(int i, char c) {
        bs[(unsigned char)t[i] & 127][i] = 0;
        t[i] = c;
        bs[(unsigned char)c & 127][i] = 1;
    }
    bitset<N> match(const string &p) const {
        bitset<N> oc;
        int n = t.size(), m = p.size();
        if (m > n) return oc;
        oc.set();
        oc >>= N - (n - m + 1); // only starts 0..n-m
        for (int i = 0; i < m; i++)
            if (p[i] != WILD) oc &= bs[(unsigned char)p[i] & 127] >> i;
        return oc;
    }
    int count(const string &p) const { return match(p).count(); }
    vector<int> positions(const string &p) const {
        bitset<N> oc = match(p);
        vector<int> res;
        for (int i = oc._Find_first(); i < N; i = oc._Find_next(i)) res.push_back(i);
        return res;
    }
    int count_in(const string &p, int l, int r) const {
        int m = p.size();
        if (r - l + 1 < m) return 0;
        bitset<N> oc = match(p);
        return (oc >> l).count() - (oc >> (r - m + 2)).count(); // starts in [l, r - m + 1]
    }
};
