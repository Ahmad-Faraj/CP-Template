// Suffix Tree: compressed trie of all suffixes of s (Ukkonen, online), with node depths and leaf
// counts; occurrence counting/listing, longest repeated substring, distinct substrings, LCS.
// Use when: "how many times does p occur", "all positions of p", "longest substring that appears
// at least twice", "number of distinct substrings", "longest common substring of s and t", or any
// DFS over the suffix tree (substrings = paths from the root).
// Usage: Suffix_Tree st(s);
//        st.count(p);                    // occurrences of p in s (overlapping), 0 if none
//        st.positions(p);                // sorted 0-based starts of every occurrence
//        auto [len, pos] = st.longest_repeated();    // s.substr(pos, len), len 0 if none
//        st.distinct_substrings();       // non-empty, ll
//        auto [len, pos] = Suffix_Tree::lcs(s, t);   // s.substr(pos, len)
//   Traversal: nodes are st.order (BFS from root 0, parents first); for node v:
//        st.children(v); st.depth[v] (string depth); st.leaves[v] (occurrences of its string);
//        edge into v spells st.a[st.l[v] .. st.r[v]) (codes); st.is_leaf(v);
//        st.suffix_start(v) for a leaf = start of that suffix in s.
// Handles: empty s, empty p (count = |s|, positions 0..|s|-1),
//          letters outside the alphabet in p (count 0). s itself must use only the alphabet.
// Time: build O(|s| * ALPHA); count O(|p|); positions O(|p| + occ log occ)
// Indexing: 0-based positions in s; node 0 = root, node 1 is internal scratch (skip it)
// Note: alphabet is 'a'..'z' (EDIT code() and ALPHA). Memory ~ 2|s| * ALPHA ints (int32_t):
//       |s| = 5e5 is ~110 MB, keep |s| <= ~3e5 or shrink ALPHA.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Suffix_Tree {
    static constexpr int32_t ALPHA = 28;                     // EDIT: 26 letters + 2 terminals
    static int32_t code(char c) { return (int32_t)(c - 'a'); } // EDIT: char -> 0..ALPHA-3
    static constexpr int32_t SEP = ALPHA - 2, END = ALPHA - 1; // terminals, never in a pattern

    vector<int32_t> a;                       // codes of s + END
    vector<array<int32_t, ALPHA>> t;         // children, -1 = none
    vector<int32_t> l, r, p, s;              // edge [l, r) into node, parent, suffix link
    vector<int32_t> depth, leaves, order;
    int32_t v = 0, q = 0, m = 2, N = 0;

    Suffix_Tree(const string &str) {
        vector<int32_t> c;
        for (char ch : str) c.push_back(code(ch));
        c.push_back(END);
        build(c);
    }
    Suffix_Tree(const vector<int32_t> &codes) { build(codes); } // last code must be unique

    bool is_leaf(int32_t x) const { return x >= 2 && r[x] == N; }
    int suffix_start(int32_t leaf) const { return N - depth[leaf]; }
    vector<int32_t> children(int32_t x) const {
        vector<int32_t> ch;
        for (int32_t c = 0; c < ALPHA; c++)
            if (t[x][c] != -1) ch.push_back(t[x][c]);
        return ch;
    }

    // node whose path contains p (the lower end of the edge where p ends), -1 if p not a substring
    int32_t locate(const string &pat) const {
        int32_t x = 0;
        int i = 0, n = pat.size();
        while (i < n) {
            int32_t c = code(pat[i]);
            if (c < 0 || c >= SEP || t[x][c] == -1) return -1;
            x = t[x][c];
            for (int32_t j = l[x]; j < r[x] && i < n; j++, i++) {
                int32_t d = code(pat[i]);
                if (d < 0 || d >= SEP || a[j] != d) return -1;
            }
        }
        return x;
    }
    ll count(const string &pat) const {
        int32_t x = locate(pat);
        return x == -1 ? 0 : leaves[x] - (x == 0); // root: drop the empty END-only suffix
    }
    vector<int> positions(const string &pat) const {
        vector<int> res;
        int32_t x = locate(pat);
        if (x == -1) return res;
        vector<int32_t> st = {x};
        while (!st.empty()) {
            int32_t y = st.back();
            st.pop_back();
            if (is_leaf(y)) {
                if (suffix_start(y) < N - 1) res.push_back(suffix_start(y));
                continue;
            }
            for (int32_t c = 0; c < ALPHA; c++)
                if (t[y][c] != -1) st.push_back(t[y][c]);
        }
        sort(res.begin(), res.end());
        return res;
    }
    pair<int, int> longest_repeated() const { // {len, start}
        pair<int, int> best = {0, 0};
        for (int32_t x : order)
            if (x != 0 && !is_leaf(x) && depth[x] > best.first) best = {depth[x], r[x] - depth[x]};
        return best;
    }
    ll distinct_substrings() const {
        ll res = 0;
        for (int32_t x : order)
            if (x != 0) res += (r[x] - l[x]) - (is_leaf(x) ? 1 : 0); // leaf edge ends with END
        return res;
    }
    static pair<int, int> lcs(const string &x, const string &y) { // {len, start in x}
        vector<int32_t> c;
        for (char ch : x) c.push_back(code(ch));
        c.push_back(SEP);
        for (char ch : y) c.push_back(code(ch));
        c.push_back(END);
        Suffix_Tree st(c);
        int nx = x.size();
        vector<int> mask(st.t.size(), 0);
        pair<int, int> best = {0, 0};
        for (int i = (int)st.order.size() - 1; i >= 0; i--) {
            int32_t u = st.order[i];
            if (st.is_leaf(u)) mask[u] = st.suffix_start(u) <= nx ? 1 : 2;
            else if (mask[u] == 3 && u != 0 && st.depth[u] > best.first)
                best = {st.depth[u], st.r[u] - st.depth[u]};
            if (u != 0) mask[st.p[u]] |= mask[u];
        }
        return best;
    }

  private:
    void add(int32_t i, int32_t c) {
    suff:
        if (r[v] <= q) {
            if (t[v][c] == -1) {
                t[v][c] = m, l[m] = i, p[m++] = v;
                v = s[v], q = r[v];
                goto suff;
            }
            v = t[v][c], q = l[v];
        }
        if (q == -1 || c == a[q]) q++;
        else {
            l[m + 1] = i, p[m + 1] = m, l[m] = l[v], r[m] = q;
            p[m] = p[v], t[m][c] = m + 1, t[m][a[q]] = v;
            l[v] = q, p[v] = m, t[p[m]][a[l[m]]] = m;
            v = s[p[m]], q = l[m];
            while (q < r[m]) v = t[v][a[q]], q += r[v] - l[v];
            if (q == r[m]) s[m] = v;
            else s[m] = m + 2;
            q = r[v] - (q - r[m]);
            m += 2;
            goto suff;
        }
    }
    void build(const vector<int32_t> &codes) {
        a = codes;
        N = a.size();
        int32_t SZ = 2 * N + 10;
        array<int32_t, ALPHA> none;
        none.fill(-1);
        t.assign(SZ, none);
        l.assign(SZ, 0), r.assign(SZ, N), p.assign(SZ, 0), s.assign(SZ, 0);
        t[1].fill(0);
        s[0] = 1, l[0] = l[1] = -1, r[0] = r[1] = p[0] = p[1] = 0;
        for (int32_t i = 0; i < N; i++) add(i, a[i]);
        depth.assign(m, 0), leaves.assign(m, 0);
        order = {0};
        for (size_t k = 0; k < order.size(); k++) {
            int32_t x = order[k];
            for (int32_t c = 0; c < ALPHA; c++) {
                int32_t y = t[x][c];
                if (y == -1) continue;
                depth[y] = depth[x] + (r[y] - l[y]), p[y] = x;
                order.push_back(y);
            }
        }
        for (int k = (int)order.size() - 1; k >= 0; k--) {
            int32_t x = order[k];
            if (is_leaf(x)) leaves[x] = 1;
            if (x != 0) leaves[p[x]] += leaves[x];
        }
    }
};
