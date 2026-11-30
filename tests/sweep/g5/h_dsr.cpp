#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Distinct_Substrings_Range.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 4000; it++) {
        int k = rnd(1, 3), n = it < 3000 ? rnd(0, 8) : rnd(1, 40);
        string s = rstr(n, k);
        if (it % 11 == 0) s = string(n, 'a');
        vector<pair<int, int>> qs;
        int q = n ? rnd(0, 20) : 0;
        for (int i = 0; i < q; i++) { int l = rnd(0, n - 1); qs.push_back({l, rnd(l, n - 1)}); }
        if (n) for (int l = 0; l < n; l++) qs.push_back({l, n - 1}), qs.push_back({l, l});
        auto ans = distinct_substrings_range(s, qs);
        CHECK(ans.size() == qs.size(), "size");
        for (size_t i = 0; i < qs.size(); i++) {
            auto [l, r] = qs[i];
            set<string> st;
            for (int a = l; a <= r; a++) for (int b = a; b <= r; b++) st.insert(s.substr(a, b - a + 1));
            CHECK(ans[i] == (long long)st.size(), "s=%s l=%lld r=%lld got %lld want %zu", s.c_str(), l, r, ans[i], st.size());
        }
        cases++;
    }
    { string s; vector<pair<int,int>> q; CHECK(distinct_substrings_range(s, q).empty(), "empty"); }
    { string s = "\x01\xff z"; vector<pair<int,int>> q = {{0, 3}}; CHECK(distinct_substrings_range(s, q)[0] == 10, "bytes"); }
    printf("Distinct_Substrings_Range OK %lld\n", cases);
}
