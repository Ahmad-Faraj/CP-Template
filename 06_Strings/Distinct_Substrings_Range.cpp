// Distinct Substrings Range: number of distinct substrings of s[l..r] for many queries, offline
// (suffix automaton + link-cut "last occurrence" painting + range-add BIT).
// Use when: "how many distinct substrings does s[l..r] have" (HackerRank How Many Substrings,
//           gym 102129 I), q and n up to ~1e5 - 2e5.
// Usage: vector<long long> ans = distinct_substrings_range(s, queries);
//        // queries = vector<pair<int,int>> {l, r}; ans[i] answers queries[i]
// Handles: l == r (1), repeated letters, any char values (transitions in a map).
// Time: O(n log^2 n + q log n) amortised | memory O(n) (map transitions)
// Indexing: 0-based, inclusive l <= r.

#include <bits/stdc++.h>
using namespace std;

vector<long long> distinct_substrings_range(const string &s, const vector<pair<int, int>> &qs) {
    int n = (int)s.size(), q = (int)qs.size();
    vector<long long> ans(q, 0);
    if (!n) return ans;
    // suffix automaton, states 0..sz-1
    vector<int> len(2 * n + 1, 0), link(2 * n + 1, -1), pos(n + 1);
    vector<map<char, int>> nx(2 * n + 1);
    int sz = 1, last = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        int cur = sz++, p = last;
        len[cur] = len[last] + 1;
        while (p != -1 && !nx[p].count(c)) nx[p][c] = cur, p = link[p];
        if (p == -1) link[cur] = 0;
        else {
            int x = nx[p][c];
            if (len[p] + 1 == len[x]) link[cur] = x;
            else {
                int cl = sz++;
                len[cl] = len[p] + 1, nx[cl] = nx[x], link[cl] = link[x];
                while (p != -1 && nx[p].count(c) && nx[p][c] == x) nx[p][c] = cl, p = link[p];
                link[x] = link[cur] = cl;
            }
        }
        last = cur, pos[i + 1] = cur + 1; // LCT node = state + 1
    }
    // link-cut tree over suffix links (node v = state v - 1, node 0 = null)
    int V = sz + 1;
    vector<int> par(V, 0), lz(V, 0), lastv(V, 0);
    vector<array<int, 2>> ch(V, {0, 0});
    for (int v = 1; v <= sz; v++) par[v] = link[v - 1] + 1; // root's par = 0
    auto mark = [&](int x, int v) { lz[x] = lastv[x] = v; };
    auto push = [&](int x) {
        if (lz[x]) {
            if (ch[x][0]) mark(ch[x][0], lz[x]);
            if (ch[x][1]) mark(ch[x][1], lz[x]);
            lz[x] = 0;
        }
    };
    auto is_root = [&](int x) { return ch[par[x]][0] != x && ch[par[x]][1] != x; };
    auto rotate = [&](int x) {
        int y = par[x], z = par[y], k = ch[y][1] == x;
        if (!is_root(y)) ch[z][ch[z][1] == y] = x;
        ch[y][k] = ch[x][!k];
        if (ch[x][!k]) par[ch[x][!k]] = y;
        ch[x][!k] = y, par[y] = x, par[x] = z;
    };
    vector<int> stk;
    auto splay = [&](int x) {
        stk.clear(), stk.push_back(x);
        for (int i = x; !is_root(i); i = par[i]) stk.push_back(par[i]);
        while (!stk.empty()) push(stk.back()), stk.pop_back();
        while (!is_root(x)) {
            int y = par[x], z = par[y];
            if (!is_root(y)) rotate((ch[y][1] == x) == (ch[z][1] == y) ? y : x);
            rotate(x);
        }
    };
    // BIT with range add / range sum over start positions 1..n
    vector<long long> b1(n + 2, 0), b2(n + 2, 0);
    auto upd = [&](int i, long long v) {
        for (int j = i; j <= n; j += j & -j) b1[j] += v, b2[j] += v * (i - 1);
    };
    auto range_add = [&](int l, int r, long long v) { if (l <= r) upd(l, v), upd(r + 1, -v); };
    auto pref = [&](int i) {
        long long a = 0, b = 0;
        for (int j = i; j > 0; j -= j & -j) a += b1[j], b += b2[j];
        return a * i - b;
    };
    vector<vector<pair<int, int>>> byR(n + 1);
    for (int id = 0; id < q; id++) byR[qs[id].second + 1].push_back({qs[id].first + 1, id});
    vector<pair<int, int>> mods;
    for (int i = 1; i <= n; i++) {
        range_add(1, i, 1); // substrings ending at i: start positions 1..i
        // access(pos[i]) and paint the root path with i, recording old paint per segment
        mods.clear();
        for (int x = pos[i], z = 0; x; z = x, x = par[x]) {
            splay(x);
            mods.push_back({len[x - 1], lastv[x]});
            ch[x][1] = z;
            mark(x, i);
        }
        int lo = 0; // lengths (lo, L] last ended at position e: starts e-L+1 .. e-lo
        for (int j = (int)mods.size() - 1; j >= 1; j--) {
            auto [L, e] = mods[j];
            if (L) {
                if (e) range_add(e - L + 1, e - lo, -1);
                lo = L;
            }
        }
        for (auto [l, id] : byR[i]) ans[id] = pref(i) - pref(l - 1);
    }
    return ans;
}
