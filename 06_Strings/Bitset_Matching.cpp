// Use when: occurrences of p ('?' matches any char) in t with updates t[i] = c, n, |p| ~1e5.
// Usage: static Bitset_Matching<N> bm; bm.init(t);   // N > |t|, static: it is big
//        match(p)[i] = p starts at i; count(p); positions(p); count_in(p, l, r) inside t[l..r]
// Time: match O(|p| N / 64) · chars 0..127 · memory 16 N bytes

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
