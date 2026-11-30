// Use when:
//   - all occurrences of p in s
//   - periods / borders of s, is s some t repeated
//   - shortest string that starts with b and contains a
// Note: z[0] = 0. match overwrites z. No '#' in text or pattern; pattern non-empty.

#include <bits/stdc++.h>
using namespace std;

struct Zfunctions {
    vector<int> z;

    void build(const string &s) { // fills z for s
        int n = s.size();
        z.assign(n, 0);
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i <= r) z[i] = min(r - i + 1, z[i - l]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
        }
    }

    int operator[](int i) { return z[i]; } // z[i]

    vector<int> match(const string &s, const string &pattern) { // starts of pattern in s
        vector<int> ans;
        int m = pattern.size();
        string t = pattern + "#" + s;
        build(t);
        for (int i = m + 1; i < (int)t.size(); i++)
            if (z[i] >= m) ans.push_back(i - m - 1);
        return ans;
    }

    // shortest string that starts with b and contains a
    string minString(const string &a, const string &b) {
        string s = a + b;
        int n = s.size(), na = a.size(), maxMatch = 0;
        vector<int> z(n);
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i <= r) z[i] = min(z[i - l], r - i + 1);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) l = i, r = i + z[i], z[i]++;
            if (i >= na) {
                if (z[i] >= na) return b;
                if (z[i] + i == n) maxMatch = max(maxMatch, z[i]);
            }
        }
        return b + a.substr(maxMatch);
    }

    void print() { // debug: prints z
        for (int x : z) cout << x << ' ';
        cout << '\n';
    }
};
