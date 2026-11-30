#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Palindrome_Range_Queries.cpp"
#include "common.h"
bool pal(const string &x) { return string(x.rbegin(), x.rend()) == x; }
signed main() {
    int cases = 0;
    for (int it = 0; it < 4000; it++) {
        int k = rnd(1, 3), n = it < 3000 ? rnd(1, 9) : rnd(1, 50);
        string s = rstr(n, k);
        if (it % 9 == 0) s = string(n, 'a');
        Palindrome_Range_Queries pq(s);
        vector<pair<int,int>> qs;
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) if (n <= 9 || rnd(0, 20) == 0) qs.push_back({l, r});
        auto c = pq.count_offline(qs);
        for (size_t i = 0; i < qs.size(); i++) {
            auto [l, r] = qs[i];
            long long br = 0; int bl = 0;
            for (int a = l; a <= r; a++) for (int b = a; b <= r; b++) if (pal(s.substr(a, b - a + 1))) br++, bl = max(bl, b - a + 1);
            CHECK(c[i] == br, "count s=%s l=%lld r=%lld got %lld want %lld", s.c_str(), l, r, c[i], br);
            auto [st, ln] = pq.longest(l, r);
            CHECK(ln == bl && st >= l && st + ln - 1 <= r && pal(s.substr(st, ln)), "longest s=%s l=%lld r=%lld", s.c_str(), l, r);
        }
        cases++;
    }
    { Palindrome_Range_Queries pq(""); vector<pair<int,int>> q; CHECK(pq.count_offline(q).empty(), "empty"); }
    printf("Palindrome_Range_Queries OK %lld\n", cases);
}
