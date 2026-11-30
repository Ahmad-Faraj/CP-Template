// Use when:
//   - smallest cyclic shift (CSES 1110)
//   - are two strings rotations of each other (compare their smallest rotations)
// Note: compares plain (signed) char: bytes > 127 sort differently from std::string.

#include <bits/stdc++.h>
using namespace std;

string least_rotation(string s) {
    s += s;
    vector<int> f(s.size(), -1);
    int k = 0;
    for (int j = 1; j < (int)s.size(); j++) {
        char sj = s[j];
        int i = f[j - k - 1];
        while (i != -1 && sj != s[k + i + 1]) {
            if (sj < s[k + i + 1]) k = j - i - 1;
            i = f[i];
        }
        if (sj != s[k + i + 1]) {
            if (sj < s[k]) k = j;
            f[j - k] = -1;
        } else
            f[j - k] = i + 1;
    }
    return s.substr(k, s.size() / 2);
}
