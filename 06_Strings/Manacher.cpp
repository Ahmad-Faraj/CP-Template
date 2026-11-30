// Use when: longest palindromic substring, is s[l..r] a palindrome in O(1).
// Usage: manacher m(s); m.checkPalindrome(l, r); m.getLongest(c, odd): odd centred at c, even
//        between c and c + 1 · 0-based · after build s = "#a#b#", p[i] - 1 = length there
// Note: s must not contain '#'.

#include <bits/stdc++.h>
using namespace std;

struct manacher {
    vector<long long> p;
    string s;
    manacher(string str) {
        s = str;
        build();
    }
    void build() {
        string t = "#";
        for (auto c : s) t += c, t += "#";
        int n = t.size();
        s = t;
        p.assign(n, 1);
        run_manacher(t);
    }
    void run_manacher(const string &t) {
        int n = t.size();
        long long l = 0, r = 0;
        for (int i = 1; i < n; i++) {
            if (i <= r)
                p[i] = min(p[l + r - i], r - i + 1);
            else
                p[i] = 1;

            while (i - p[i] >= 0 && i + p[i] < n && t[i - p[i]] == t[i + p[i]]) p[i]++;
            if (i + p[i] - 1 > r) {
                l = i - p[i] + 1;
                r = i + p[i] - 1;
            }
        }
    }
    long long getLongest(int cen, bool odd) {
        long long pos = 2 * cen + 1 + (!odd);
        return p[pos] - 1;
    }
    bool checkPalindrome(int l, int r) {
        int len = r - l + 1;
        int cen = (l + r) / 2;
        if (len & 1) return getLongest(cen, true) >= len;
        return getLongest(cen, false) >= len;
    }
};
