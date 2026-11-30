// Use when: smallest cyclic shift (CSES 1110), split s = w1 >= w2 >= ... with each wi smaller
// than all its proper suffixes.
// Usage: int k = min_rotation(s);   // s.substr(k) + s.substr(0, k) is the smallest
//        lyndon_factorization(s) = {start, length} pairs; lyndon_words(s)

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
