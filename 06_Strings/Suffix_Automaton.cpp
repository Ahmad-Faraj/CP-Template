// Use when:
//   - number of distinct substrings (CSES 2105)
//   - occurrences / first position of many patterns in s
//   - k-th smallest substring, distinct or with repeats (CSES 2108 / 2109)
//   - longest common substring of s and t (SPOJ LCS)
// Note: online: extend(c) per char, then prepare() before occurrences / kth. 0-based positions.
//       'a'..'z' (EDIT K / BASE). Memory 2n K ints (~21 MB at n = 1e5).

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

    int new_state(int l) { // internal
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

    void extend(char ch) { // append ch to s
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
    void prepare() { // fills cnt; call after the last extend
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

    int walk(const string& p) const { // state reached by p, -1 if p is not a substring
        int v = 0;
        for (char ch : p) {
            int c = ch - BASE;
            if (c < 0 || c >= K || nxt[v][c] == -1) return -1;
            v = nxt[v][c];
        }
        return v;
    }
    bool is_substring(const string& p) const { return walk(p) != -1; } // does p occur
    ll occurrences(const string& p) const { // times p occurs in s (0 for empty p)
        int v = walk(p);
        return v <= 0 ? 0 : cnt[v];
    }
    int first_occurrence(const string& p) const { // first start of p, -1 if none
        int v = walk(p);
        if (v == -1) return -1;
        return p.empty() ? 0 : firstpos[v] - (int)p.size() + 1;
    }
    ll distinct_substrings() const { // distinct non-empty substrings
        ll r = 0;
        for (int v = 1; v < sz; v++) r += len[v] - len[link[v]];
        return r;
    }

    // k-th smallest substring, 1-based k (distinct = false: repeats counted), "" if none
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
