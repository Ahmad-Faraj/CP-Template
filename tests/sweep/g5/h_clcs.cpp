#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Cyclic_LCS.cpp"
#include "common.h"
int lcs(const string &a, const string &b) {
    vector<vector<int>> d(a.size() + 1, vector<int>(b.size() + 1, 0));
    for (size_t i = 1; i <= a.size(); i++) for (size_t j = 1; j <= b.size(); j++)
        d[i][j] = a[i-1] == b[j-1] ? d[i-1][j-1] + 1 : max(d[i-1][j], d[i][j-1]);
    return d[a.size()][b.size()];
}
signed main() {
    int cases = 0;
    for (int it = 0; it < 6000; it++) {
        int k = rnd(1, 3), ln = it < 4000 ? 8 : 25;
        string s = rstr(rnd(0, ln), k), t = rstr(rnd(0, ln), k);
        int br = 0;
        for (size_t a = 0; a < max<size_t>(1, s.size()); a++) for (size_t b = 0; b < max<size_t>(1, t.size()); b++) {
            string x = s.empty() ? s : s.substr(a) + s.substr(0, a), y = t.empty() ? t : t.substr(b) + t.substr(0, b);
            br = max(br, lcs(x, y));
        }
        CHECK(cyclic_lcs(s, t) == br, "s=%s t=%s got %lld want %lld", s.c_str(), t.c_str(), (long long)cyclic_lcs(s, t), br);
        vector<int> vs(s.begin(), s.end()), vt(t.begin(), t.end());
        CHECK(cyclic_lcs(vs, vt) == br, "vec");
        cases++;
    }
    printf("Cyclic_LCS OK %lld\n", cases);
}
