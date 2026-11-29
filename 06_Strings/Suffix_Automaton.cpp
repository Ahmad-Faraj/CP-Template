// Suffix Automaton: minimal DFA of all substrings of s; occurrence counts, distinct substrings,
// k-th smallest substring, first occurrence, longest common substring with another string.
// Use when: "number of distinct substrings" (CSES 2105), "how many times does p occur in s"
// (many patterns), "k-th lexicographically smallest substring" (CSES 2108 / 2109, SPOJ SUBLEX),
// "longest common substring of s and t" (SPOJ LCS), "is p a substring of s".
// Usage: Suffix_Automaton sa(s);                    // builds + counts (or: sa.extend(c) online,
//                                                    //   then sa.prepare() before cnt/kth)
//        sa.is_substring(p); sa.occurrences(p);     // count of (possibly overlapping) matches
//        sa.first_occurrence(p);                    // 0-based start of first match, -1 if none
//        sa.distinct_substrings();                  // non-empty, ll
//        sa.kth(k, true);                           // k-th (1-based) distinct substring; false =
//                                                    //   count every occurrence; "" if k too big
//        auto [len, pos] = sa.lcs(t);               // longest common substring: t.substr(pos, len)
//        sa.len[v], sa.link[v], sa.cnt[v] (endpos size), states 0..sz-1, 0 = root
// Handles: empty s, empty p (is_substring true, occurrences 0), letters outside the alphabet in
//          p / t (treated as "no match"), repeated letters, online extension.
// Time: build O(n K) | is_substring / occurrences / first_occurrence O(|p|) | lcs O(|t|)
//       | kth O(|answer| * K) | prepare O(n K)
// Indexing: positions 0-based
// Note: alphabet = K letters starting at BASE (default 'a'..'z'); EDIT for other alphabets.
//       Memory 2n states * K * 4 bytes (~ 21 MB for n = 1e5, K = 26). Up to 2n - 1 states.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <int K = 26, char BASE = 'a'> struct Suffix_Automaton {
    vector<array<int32_t, K>> nxt;
    vector<int> len, link, firstpos;
    vector<ll> cnt, sub;   // cnt = endpos size, sub = number of paths (for kth)
    vector<bool> is_clone;
    int sz = 0, last = 0;
    bool sub_distinct = true;

    int new_state(int l) {
        nxt.push_back({});
        nxt.back().fill(-1);
        len.push_back(l), link.push_back(-1), firstpos.push_back(0), is_clone.push_back(false);
        return sz++;
    }
    Suffix_Automaton() { new_state(0); }
    Suffix_Automaton(const string& s) {
        nxt.reserve(2 * s.size() + 1);
        new_state(0);
        for (char ch : s) extend(ch);
        prepare();
    }

    void extend(char ch) {
        int c = ch - BASE;
        int cur = new_state(len[last] + 1);
        firstpos[cur] = len[cur] - 1;
        int p = last;
        while (p != -1 && nxt[p][c] == -1) nxt[p][c] = cur, p = link[p];
        if (p == -1) link[cur] = 0;
        else {
            int q = nxt[p][c];
            if (len[p] + 1 == len[q]) link[cur] = q;
            else {
                int cl = new_state(len[p] + 1);
                nxt[cl] = nxt[q], link[cl] = link[q], firstpos[cl] = firstpos[q];
                is_clone[cl] = true;
                while (p != -1 && nxt[p][c] == q) nxt[p][c] = cl, p = link[p];
                link[q] = link[cur] = cl;
            }
        }
        last = cur;
    }

    vector<int> order;   // states by increasing len
    void prepare() {
        int mx = *max_element(len.begin(), len.end());
        vector<int> bucket(mx + 2, 0);
        for (int v = 0; v < sz; v++) bucket[len[v]]++;
        for (int i = 1; i <= mx; i++) bucket[i] += bucket[i - 1];
        order.assign(sz, 0);
        for (int v = sz - 1; v >= 0; v--) order[--bucket[len[v]]] = v;
        cnt.assign(sz, 0);
        for (int v = 1; v < sz; v++) cnt[v] = is_clone[v] ? 0 : 1;
        for (int i = sz - 1; i > 0; i--) cnt[link[order[i]]] += cnt[order[i]];
        sub.clear();
    }

    int walk(const string& p) const {
        int v = 0;
        for (char ch : p) {
            int c = ch - BASE;
            if (c < 0 || c >= K || nxt[v][c] == -1) return -1;
            v = nxt[v][c];
        }
        return v;
    }
    bool is_substring(const string& p) const { return walk(p) != -1; }
    ll occurrences(const string& p) const {
        int v = walk(p);
        return v <= 0 ? 0 : cnt[v];
    }
    int first_occurrence(const string& p) const {
        int v = walk(p);
        if (v == -1) return -1;
        return p.empty() ? 0 : firstpos[v] - (int)p.size() + 1;
    }
    ll distinct_substrings() const {
        ll r = 0;
        for (int v = 1; v < sz; v++) r += len[v] - len[link[v]];
        return r;
    }

    string kth(ll k, bool distinct = true) {
        if (sub.empty() || sub_distinct != distinct) {
            sub_distinct = distinct;
            sub.assign(sz, 0);
            for (int i = sz - 1; i >= 0; i--) {
                int v = order[i];
                sub[v] = v == 0 ? 0 : (distinct ? 1 : cnt[v]);
                for (int c = 0; c < K; c++)
                    if (nxt[v][c] != -1) sub[v] += sub[nxt[v][c]];
            }
        }
        if (k < 1 || k > sub[0]) return "";
        string res;
        int v = 0;
        while (k > 0) {
            for (int c = 0; c < K; c++) {
                int u = nxt[v][c];
                if (u == -1) continue;
                if (k <= sub[u]) {
                    res += char(BASE + c);
                    k -= distinct ? 1 : cnt[u];
                    v = u;
                    break;
                }
                k -= sub[u];
            }
        }
        return res;
    }

    pair<int, int> lcs(const string& t) const {   // {length, start in t}
        int v = 0, l = 0, best = 0, pos = 0;
        for (int i = 0; i < (int)t.size(); i++) {
            int c = t[i] - BASE;
            if (c < 0 || c >= K) { v = 0, l = 0; continue; }
            while (v && nxt[v][c] == -1) v = link[v], l = len[v];
            if (nxt[v][c] != -1) v = nxt[v][c], l++;
            if (l > best) best = l, pos = i - l + 1;
        }
        return {best, pos};
    }
};
