// Palindrome Range Queries: number of palindromic substrings inside s[l..r] (offline, many
// queries) and the longest palindrome inside s[l..r] (online).
// Use when: "how many palindromic substrings does s[l..r] have" (CF 245H), "longest palindromic
//           substring of the substring s[l..r]", q and n up to ~2e5 / 1e6.
// Usage: Palindrome_Range_Queries pq(s);
//        vector<long long> c = pq.count_offline(queries);  // queries: vector<pair<int,int>> {l, r}
//        auto [st, ln] = pq.longest(l, r);                    // s.substr(st, ln) is a longest one
// Handles: l == r (count 1, length 1), odd and even palindromes, any char values.
// Time: build O(n log n) | count_offline O((n + q) log n) | longest O(log n)
// Indexing: 0-based, inclusive l <= r. Counts are with multiplicity (positions), not distinct.

#include <bits/stdc++.h>
using namespace std;

struct Palindrome_Range_Queries {
    int n;
    vector<int> d1, d2; // d1[i]: odd palindromes centred at i; d2[i]: even ones s[i-k..i+k-1]
    vector<vector<int>> sp1, sp2; // sparse tables of argmax over d1 / d2

    Palindrome_Range_Queries(const string &s) : n((int)s.size()) {
        d1.assign(n, 0), d2.assign(n, 0);
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 1 : min(d1[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) k++;
            d1[i] = k--;
            if (i + k > r) l = i - k, r = i + k;
        }
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : min(d2[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) k++;
            d2[i] = k--;
            if (i + k > r) l = i - k - 1, r = i + k;
        }
        build(sp1, d1), build(sp2, d2);
    }

    void build(vector<vector<int>> &sp, const vector<int> &d) {
        int LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        sp.assign(LOG, vector<int>(n));
        iota(sp[0].begin(), sp[0].end(), 0);
        for (int k = 1; k < LOG; k++)
            for (int i = 0; i + (1 << k) <= n; i++) {
                int a = sp[k - 1][i], b = sp[k - 1][i + (1 << (k - 1))];
                sp[k][i] = d[a] >= d[b] ? a : b;
            }
    }
    int arg_max(const vector<vector<int>> &sp, const vector<int> &d, int l, int r) {
        int k = 31 - __builtin_clz((unsigned)(r - l + 1));
        int a = sp[k][l], b = sp[k][r - (1 << k) + 1];
        return d[a] >= d[b] ? a : b;
    }

    // longest palindrome inside s[l..r]: returns {start, length}
    pair<int, int> longest(int l, int r) {
        pair<int, int> best = {l, 1};
        // odd, radius k (length 2k-1): need a centre c in [l+k-1, r-k+1] with d1[c] >= k
        int lo = 1, hi = (r - l + 2) / 2;
        while (lo < hi) {
            int k = (lo + hi + 1) / 2;
            int c = arg_max(sp1, d1, l + k - 1, r - k + 1);
            if (d1[c] >= k) lo = k; else hi = k - 1;
        }
        { int c = arg_max(sp1, d1, l + lo - 1, r - lo + 1); best = {c - lo + 1, 2 * lo - 1}; }
        // even, half k (length 2k): need i in [l+k, r-k+1] with d2[i] >= k
        lo = 0, hi = (r - l + 1) / 2;
        while (lo < hi) {
            int k = (lo + hi + 1) / 2;
            int i = arg_max(sp2, d2, l + k, r - k + 1);
            if (d2[i] >= k) lo = k; else hi = k - 1;
        }
        if (lo > 0 && 2 * lo > best.second) {
            int i = arg_max(sp2, d2, l + lo, r - lo + 1);
            best = {i - lo, 2 * lo};
        }
        return best;
    }

    // number of palindromic substrings (with positions) inside each s[l..r]
    vector<long long> count_offline(const vector<pair<int, int>> &qs) {
        int q = (int)qs.size();
        vector<long long> ans(q, 0);
        // piece: sum over c in [x, y] of min(a[c], X), added to ans[id] with sign
        struct Piece { int x, y; long long X; int id; };
        vector<Piece> P[4];
        auto ar = [](long long a, long long b) { return a > b ? 0LL : (a + b) * (b - a + 1) / 2; };
        for (int id = 0; id < q; id++) {
            int l = qs[id].first, r = qs[id].second, m = (l + r) / 2;
            // odd: c <= m -> c + min(d1-c, 1-l); c > m -> -c + min(d1+c, r+1)
            P[0].push_back({l, m, 1LL - l, id});
            ans[id] += ar(l, m);
            if (m < r) P[1].push_back({m + 1, r, r + 1LL, id}), ans[id] -= ar(m + 1, r);
            // even: i <= m -> i + min(d2-i, -l); i > m -> -i + min(d2+i, r+1)
            P[2].push_back({l, m, -1LL * l, id}), ans[id] += ar(l, m);
            if (m < r) P[3].push_back({m + 1, r, r + 1LL, id}), ans[id] -= ar(m + 1, r);
        }
        for (int t = 0; t < 4; t++) {
            vector<long long> a(n);
            for (int c = 0; c < n; c++) {
                long long d = (t < 2 ? d1[c] : d2[c]);
                a[c] = (t % 2 == 0) ? d - c : d + c;
            }
            vector<int> ord(n);
            iota(ord.begin(), ord.end(), 0);
            sort(ord.begin(), ord.end(), [&](int i, int j) { return a[i] < a[j]; });
            sort(P[t].begin(), P[t].end(), [](const Piece &u, const Piece &v) {
                return u.X < v.X;
            });
            vector<long long> bc(n + 1, 0), bs(n + 1, 0);
            auto add = [&](int i, long long v) {
                for (i++; i <= n; i += i & -i) bc[i]++, bs[i] += v;
            };
            auto pre = [&](int i, long long &c, long long &sm) { // over [0, i)
                c = sm = 0;
                for (; i > 0; i -= i & -i) c += bc[i], sm += bs[i];
            };
            int ptr = 0;
            for (auto &p : P[t]) {
                while (ptr < n && a[ord[ptr]] <= p.X) add(ord[ptr], a[ord[ptr]]), ptr++;
                long long c1, s1, c2, s2;
                pre(p.y + 1, c1, s1), pre(p.x, c2, s2);
                long long cnt = c1 - c2, sm = s1 - s2;
                long long total = p.y - p.x + 1;
                long long val = sm + (total - cnt) * p.X;
                ans[p.id] += val;
            }
        }
        return ans;
    }
};
