// Use when:
//   - suffix array of an integer sequence or a huge alphabet
//   - longest repeated / common part of arrays (join them with distinct separator values)
// Usage: sa.p[r] = start of the r-th smallest suffix, sa.c[i] = rank, sa.lcp[r] = LCP(r-1, r)
// Note: values >= 1 (compress): a 0 sentinel is appended, p[0] = |v|. Same struct name as
//       Suffix_Array.cpp: paste one.

#include <bits/stdc++.h>
using namespace std;

struct SuffixArray {
    vector<int> s;
    int n;
    vector<int> p, c, lcp;

    SuffixArray() = default;

    explicit SuffixArray(const vector<int> &v) : s(v), n((int)v.size() + 1) {
        s.push_back(0);
        p = c = lcp = vector<int>(n);
        build();
        build_lcp();
    }

    // internal: the constructor calls the three builders below
    void count_sort() {
        vector<int> cnt(n, 0), pos(n, 0), p_new(n);
        for (auto &x : c) cnt[x]++;
        for (int i = 1; i < n; i++) pos[i] = pos[i - 1] + cnt[i - 1];
        for (auto &x : p) p_new[pos[c[x]]++] = x;
        p = p_new;
    }

    void build() {
        vector<pair<int, int>> a(n);
        for (int i = 0; i < n; i++) a[i] = {s[i], i};
        sort(a.begin(), a.end());
        for (int i = 0; i < n; i++) p[i] = a[i].second;
        c[p[0]] = 0;
        for (int i = 1; i < n; i++) c[p[i]] = c[p[i - 1]] + (a[i].first != a[i - 1].first);
        for (int k = 0; (1 << k) < n; k++) {
            for (int i = 0; i < n; i++) p[i] = (p[i] - (1 << k) + n) % n;
            count_sort();
            vector<int> c_new(n);
            c_new[p[0]] = 0;
            for (int i = 1; i < n; i++) {
                pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << k)) % n]};
                pair<int, int> now = {c[p[i]], c[(p[i] + (1 << k)) % n]};
                c_new[p[i]] = c_new[p[i - 1]] + (prev != now);
            }
            c = c_new;
        }
    }

    void build_lcp() {
        int k = 0;
        for (int i = 0; i < n - 1; i++) {
            int pi = c[i], j = p[pi - 1];
            while (s[i + k] == s[j + k]) k++;
            lcp[pi] = k;
            if (k > 0) k--;
        }
    }
};
