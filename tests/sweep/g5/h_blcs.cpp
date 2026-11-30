#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Bitset_LCS.cpp"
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
        int k = rnd(1, 3);
        int ln = it < 3000 ? 8 : 150;
        string a = rstr(rnd(0, ln), k), b = rstr(rnd(0, ln), k + rnd(0, 1));
        CHECK(bitset_lcs(a, b) == lcs(a, b), "a=%s b=%s", a.c_str(), b.c_str());
        vector<int> pr;
        bitset_lcs(a, b, [&](int i, int len) { CHECK((int)pr.size() == i, "order"); pr.push_back(len); });
        for (int i = 0; i < (int)b.size(); i++) CHECK(pr[i] == lcs(a, b.substr(0, i + 1)), "prefix");
        vector<int> va(a.begin(), a.end()), vb(b.begin(), b.end());
        CHECK(bitset_lcs(va, vb) == lcs(a, b), "vec");
        vector<long long> big = {(long long)1e18, -5, (long long)1e18}, big2 = {(long long)1e18, (long long)1e18};
        CHECK(bitset_lcs(big, big2) == 2, "big");
        cases++;
    }
    string s1(64, 'a'), s2(64, 'a'); CHECK(bitset_lcs(s1, s2) == 64, "64");
    string s3(128, 'a'); CHECK(bitset_lcs(s3, s1) == 64, "128");
    printf("Bitset_LCS OK %lld\n", cases);
}
