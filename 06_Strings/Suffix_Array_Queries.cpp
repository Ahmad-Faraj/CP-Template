// Suffix Array Queries: suffix array + LCP + sparse table answering substring questions by
// POSITION: LCP / compare of any two substrings, occurrences of s[l..r] in s, k-th distinct
// substring, pattern counting.
// Use when: "compare s[a..b] with s[c..d] lexicographically", "how many times does s[l..r] occur",
//           "k-th smallest distinct substring", "LCP of two suffixes", many such queries.
// Usage: Suffix_Array_Queries S(s);
//        S.sa[k] (k-th smallest suffix), S.rnk[i], S.lcp[k] = LCP(sa[k-1], sa[k]), lcp[0] = 0
//        S.lcp_suffix(i, j);  S.lcp_sub(l1, r1, l2, r2);  S.compare(l1, r1, l2, r2) -> -1 / 0 / 1
//        S.occurrences(l, r);         // times s[l..r] occurs in s (overlapping)
//        auto [lo, hi] = S.rank_range(l, r);  // sa[lo..hi] = all starts of s[l..r]
//        S.count(p);  S.distinct();   // occurrences of a pattern string, # distinct substrings
//        auto [st, ln] = S.kth_distinct(k);   // k-th (1-based) distinct substring, {-1, 0} if none
// Handles: n = 1, equal substrings, prefixes (shorter < longer), any char values.
// Time: build O(n log n) | lcp / compare O(1) | occurrences, kth_distinct O(log n)
//       | count O(m log n)
// Indexing: 0-based, inclusive ranges l <= r. sa / rnk / lcp are over the n real suffixes.
// Note: sparse table is n * log n ints (~80 MB at n = 1e6).

#include <bits/stdc++.h>
using namespace std;

struct Suffix_Array_Queries {
    string s;
    int n;
    vector<int> sa, rnk, lcp;
    vector<vector<int>> sp;
    vector<long long> pref; // pref[k] = distinct substrings contributed by sa[0..k-1]

    Suffix_Array_Queries(const string &str) : s(str), n((int)str.size()) {
        int N = n + 1, lim = 257;
        vector<int> x(N, 0), y(N), ws(max(N, lim)), a(N);
        for (int i = 0; i < n; i++) x[i] = (unsigned char)s[i] + 1;
        iota(a.begin(), a.end(), 0);
        for (int j = 0, p = 0; p < N; j = max((int)1, j * 2), lim = p) {
            p = j;
            iota(y.begin(), y.end(), N - j);
            for (int i = 0; i < N; i++) if (a[i] >= j) y[p++] = a[i] - j;
            fill(ws.begin(), ws.end(), 0);
            for (int i = 0; i < N; i++) ws[x[i]]++;
            for (int i = 1; i < lim; i++) ws[i] += ws[i - 1];
            for (int i = N; i--;) a[--ws[x[y[i]]]] = y[i];
            swap(x, y), p = 1, x[a[0]] = 0;
            for (int i = 1; i < N; i++) {
                int u = a[i - 1], v = a[i];
                bool same = y[u] == y[v] && u + j < N && v + j < N && y[u + j] == y[v + j];
                x[v] = same ? p - 1 : p++;
            }
        }
        sa.assign(a.begin() + 1, a.end()); // drop the empty suffix
        rnk.assign(n, 0), lcp.assign(n, 0);
        for (int k = 0; k < n; k++) rnk[sa[k]] = k;
        for (int i = 0, h = 0; i < n; i++) { // Kasai
            if (h) h--;
            if (rnk[i] == 0) { h = 0; continue; }
            int j = sa[rnk[i] - 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rnk[i]] = h;
        }
        int LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        sp.assign(LOG, lcp);
        for (int k = 1; k < LOG; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                sp[k][i] = min(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
        pref.assign(n + 1, 0);
        for (int k = 0; k < n; k++) pref[k + 1] = pref[k] + (n - sa[k] - lcp[k]);
    }

    int range_min(int l, int r) { // min lcp[l..r], l <= r
        int k = 31 - __builtin_clz((unsigned)(r - l + 1));
        return min(sp[k][l], sp[k][r - (1 << k) + 1]);
    }
    int lcp_suffix(int i, int j) { // LCP of suffixes starting at i and j
        if (i == j) return n - i;
        int a = rnk[i], b = rnk[j];
        if (a > b) swap(a, b);
        return range_min(a + 1, b);
    }
    int lcp_sub(int l1, int r1, int l2, int r2) {
        return min({lcp_suffix(l1, l2), r1 - l1 + 1, r2 - l2 + 1});
    }
    int compare(int l1, int r1, int l2, int r2) { // -1: s[l1..r1] < s[l2..r2], 0 equal, 1 greater
        int len1 = r1 - l1 + 1, len2 = r2 - l2 + 1, h = lcp_sub(l1, r1, l2, r2);
        if (h == min(len1, len2)) return len1 == len2 ? 0 : (len1 < len2 ? -1 : 1);
        return s[l1 + h] < s[l2 + h] ? -1 : 1;
    }
    pair<int, int> rank_range(int l, int r) { // ranks whose suffix starts with s[l..r]
        int len = r - l + 1, k = rnk[l], lo = k, hi = k, top = 1;
        while (top < n) top <<= 1;
        for (int step = top; step; step >>= 1) {
            if (lo - step >= 0 && range_min(lo - step + 1, k) >= len) lo -= step;
            if (hi + step < n && range_min(k + 1, hi + step) >= len) hi += step;
        }
        return {lo, hi};
    }
    int occurrences(int l, int r) {
        auto [lo, hi] = rank_range(l, r);
        return hi - lo + 1;
    }
    int count(const string &p) { // occurrences of pattern p in s
        int m = (int)p.size();
        auto lo = lower_bound(sa.begin(), sa.end(), p, [&](int i, const string &q) {
            return s.compare(i, m, q) < 0;
        });
        auto hi = upper_bound(sa.begin(), sa.end(), p, [&](const string &q, int i) {
            return s.compare(i, m, q) > 0;
        });
        return (int)(hi - lo);
    }
    long long distinct() { return pref[n]; }
    pair<int, int> kth_distinct(long long k) { // {start, length} of the k-th smallest, 1-based k
        if (k < 1 || k > pref[n]) return {-1, 0};
        int r = (int)(lower_bound(pref.begin() + 1, pref.end(), k) - pref.begin()) - 1;
        return {sa[r], lcp[r] + (int)(k - pref[r])};
    }
};
