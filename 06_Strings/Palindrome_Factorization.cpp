// Palindrome Factorization: for every prefix, the minimum number of palindromes it splits into,
// the number of ways to split it into palindromes, and one optimal split.
// Use when: "split s into the fewest palindromes", "count ways to cut s into palindromic pieces",
//           "minimum cuts so every piece is a palindrome", n up to ~1e6 (O(n^2) DP too slow).
// Usage: Palindrome_Factorization pf(s);        // builds everything
//        pf.min_parts[i];  pf.ways[i];           // prefix of length i (i = 0..n), ways mod MOD
//        vector<string> parts = pf.split(i);     // one optimal split of the prefix of length i
// Handles: n = 0 (min_parts[0] = 0, ways[0] = 1), single letters, all-equal strings.
// Time: O(n log n) (series-link chains have O(log n) nodes) | split O(answer)
// Indexing: prefix lengths 0..n; min cuts = min_parts[n] - 1.
// Note: alphabet 'a'..'z' (EDIT K / BASE). MOD = 1e9 + 7 (EDIT). Memory ~ n * (K + 10) ints.

#include <bits/stdc++.h>
using namespace std;

struct Palindrome_Factorization {
    static const int K = 26;          // EDIT: alphabet size
    static const char BASE = 'a';     // EDIT: first letter
    static const long long MOD = 1000000007LL; // EDIT: modulus for ways

    string s;
    int n, sz, last;
    vector<array<int, K>> nxt;
    vector<int> len, link, diff, slink;
    vector<int> min_parts, from;      // from[i] = start of the last piece in an optimal split
    vector<long long> ways;

    Palindrome_Factorization(const string &str) : s(str), n((int)str.size()) {
        int cap = n + 3;
        nxt.assign(cap, {});
        len.assign(cap, 0), link.assign(cap, 0), diff.assign(cap, 0), slink.assign(cap, 0);
        // node 1: len -1 (imaginary root), node 2: len 0 (empty root)
        len[1] = -1, link[1] = 1, len[2] = 0, link[2] = 1;
        slink[1] = 1, slink[2] = 2;
        sz = 2, last = 2;
        const int INF = INT_MAX / 2;
        min_parts.assign(n + 1, INF), from.assign(n + 1, 0), ways.assign(n + 1, 0);
        vector<int> smin(cap, INF), sfrom(cap, 0);
        vector<long long> sways(cap, 0);
        min_parts[0] = 0, ways[0] = 1;
        for (int i = 1; i <= n; i++) {
            extend(i - 1);
            for (int v = last; len[v] > 0; v = slink[v]) {
                int j = i - (len[slink[v]] + diff[v]); // shortest palindrome of this series
                smin[v] = min_parts[j], sfrom[v] = j, sways[v] = ways[j];
                if (diff[v] == diff[link[v]]) {
                    if (smin[link[v]] < smin[v]) smin[v] = smin[link[v]], sfrom[v] = sfrom[link[v]];
                    sways[v] = (sways[v] + sways[link[v]]) % MOD;
                }
                if (smin[v] + 1 < min_parts[i]) min_parts[i] = smin[v] + 1, from[i] = sfrom[v];
                ways[i] = (ways[i] + sways[v]) % MOD;
            }
        }
    }

    void extend(int pos) {
        int c = s[pos] - BASE, cur = last;
        auto ok = [&](int v) { return pos - 1 - len[v] >= 0 && s[pos - 1 - len[v]] == s[pos]; };
        while (!ok(cur)) cur = link[cur];
        if (nxt[cur][c]) { last = nxt[cur][c]; return; }
        int v = ++sz;
        len[v] = len[cur] + 2;
        nxt[cur][c] = v;
        if (len[v] == 1) {
            link[v] = 2;
        } else {
            int w = link[cur];
            while (!ok(w)) w = link[w];
            link[v] = nxt[w][c];
        }
        diff[v] = len[v] - len[link[v]];
        slink[v] = (diff[v] == diff[link[v]]) ? slink[link[v]] : link[v];
        last = v;
    }

    vector<string> split(int i) { // one split of s[0..i) into min_parts[i] palindromes
        vector<string> res;
        while (i > 0) res.push_back(s.substr(from[i], i - from[i])), i = from[i];
        reverse(res.begin(), res.end());
        return res;
    }
};
