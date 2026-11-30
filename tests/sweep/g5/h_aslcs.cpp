#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/All_Substring_LCS.cpp"
#include "common.h"
int lcs(const string &a, const string &b) {
    vector<vector<int>> d(a.size() + 1, vector<int>(b.size() + 1, 0));
    for (size_t i = 1; i <= a.size(); i++) for (size_t j = 1; j <= b.size(); j++)
        d[i][j] = a[i-1] == b[j-1] ? d[i-1][j-1] + 1 : max(d[i-1][j], d[i][j-1]);
    return d[a.size()][b.size()];
}
signed main() {
    int cases = 0;
    for (int it = 0; it < 4000; it++) {
        int k = rnd(1, 3);
        string a = rstr(rnd(0, 8), k), b = rstr(rnd(0, 8), k);
        All_Substring_LCS A(a, b);
        auto T = A.table();
        int m = b.size();
        CHECK((int)T.size() == m, "size");
        for (int i = 0; i < m; i++) for (int j = i; j < m; j++) {
            int br = lcs(a, b.substr(i, j - i + 1));
            CHECK(A.query(i, j) == br && T[i][j] == br, "a=%s b=%s i=%lld j=%lld", a.c_str(), b.c_str(), i, j);
        }
        vector<int> va(a.begin(), a.end()), vb(b.begin(), b.end());
        All_Substring_LCS B(va, vb);
        for (int i = 0; i < m; i++) CHECK(B.query(i, m - 1) == T[i][m - 1], "vec");
        cases++;
    }
    printf("All_Substring_LCS OK %lld\n", cases);
}
