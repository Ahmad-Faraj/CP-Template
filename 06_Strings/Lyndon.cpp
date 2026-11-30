// Use when:
//   - smallest cyclic shift (CSES 1110)
//   - the statement asks for the Lyndon factorization / Duval's algorithm by name

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns the pieces as {start, length}, left to right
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

vector<string> lyndon_words(const string& s) { // the pieces as strings
    vector<string> res;
    for (auto [st, len] : lyndon_factorization(s)) res.push_back(s.substr(st, len));
    return res;
}

int min_rotation(const string& str) { // start of the smallest rotation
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
