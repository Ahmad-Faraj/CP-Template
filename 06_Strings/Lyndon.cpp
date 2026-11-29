// Lyndon: Duval's Lyndon factorization (s = w1 w2 ... wk, each wi a Lyndon word, w1 >= w2 >= ...)
// and the start of the lexicographically minimal rotation.
// Use when: "split into Lyndon words", "smallest cyclic shift" (CSES 1110), canonical form of a
// necklace, "smallest suffix / rotation" style questions.
// Usage: vector<pair<int, int>> f = lyndon_factorization(s);   // {start, length}, in order
//        vector<string> w = lyndon_words(s);
//        int k = min_rotation(s);   // s.substr(k) + s.substr(0, k) is the smallest rotation
// Handles: empty string (no factors, rotation 0), all-equal strings, periodic strings (returns
//          the smallest such k).
// Time: O(n) all
// Indexing: 0-based
// Note: compares plain char (signed for bytes > 127). Booth.cpp also gives the min rotation.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<pair<int, int>> lyndon_factorization(const string& s) {
    int n = s.size(), i = 0;
    vector<pair<int, int>> res;
    while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else k++;
            j++;
        }
        while (i <= k) {
            res.push_back({i, j - k});
            i += j - k;
        }
    }
    return res;
}

vector<string> lyndon_words(const string& s) {
    vector<string> res;
    for (auto [st, len] : lyndon_factorization(s)) res.push_back(s.substr(st, len));
    return res;
}

int min_rotation(const string& str) {
    string s = str + str;
    int n = s.size(), i = 0, ans = 0;
    while (i < n / 2) {
        ans = i;
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;
            else k++;
            j++;
        }
        while (i <= k) i += j - k;
    }
    return ans;
}
