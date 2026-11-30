#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Palindrome_Factorization.cpp"
#include "common.h"
bool pal(const string &x) { return string(x.rbegin(), x.rend()) == x; }
signed main() {
    int cases = 0;
    for (int it = 0; it < 4000; it++) {
        int k = rnd(1, 3), n = it < 3000 ? rnd(0, 10) : rnd(0, 60);
        string s = rstr(n, k);
        if (it % 9 == 0) s = string(n, 'a');
        Palindrome_Factorization pf(s);
        vector<long long> mn(n + 1, 1e9), ways(n + 1, 0); mn[0] = 0, ways[0] = 1;
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) if (pal(s.substr(j, i - j))) mn[i] = min(mn[i], mn[j] + 1), ways[i] = (ways[i] + ways[j]) % 1000000007;
        for (int i = 0; i <= n; i++) {
            CHECK(pf.min_parts[i] == mn[i] && pf.ways[i] == ways[i], "s=%s i=%lld", s.c_str(), i);
            auto sp = pf.split(i);
            CHECK((long long)sp.size() == mn[i], "split size");
            string c; for (auto &x : sp) { CHECK(pal(x) && !x.empty(), "split pal"); c += x; }
            CHECK(c == s.substr(0, i), "split concat");
        }
        cases++;
    }
    printf("Palindrome_Factorization OK %lld\n", cases);
}
