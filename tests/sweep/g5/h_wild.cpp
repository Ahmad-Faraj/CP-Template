#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Wildcard_Matching.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 5000; it++) {
        int k = rnd(1, 3), n = it < 4000 ? rnd(0, 9) : rnd(0, 60);
        char w = it % 2 ? '?' : '*';
        string t = rstr(n, k), p = rstr(rnd(0, 6), k);
        for (auto &c : t) if (rnd(0, 4) == 0) c = w;
        for (auto &c : p) if (rnd(0, 3) == 0) c = w;
        if (it % 17 == 0) for (auto &c : t) if (rnd(0,1)) c = (char)rnd(-128, 127);
        vector<int> br;
        for (int i = 0; i + (int)p.size() <= n; i++) { bool ok = 1; for (size_t j = 0; j < p.size(); j++) if (p[j] != w && t[i + j] != w && p[j] != t[i + j]) ok = 0; if (ok) br.push_back(i); }
        auto got = w == '?' ? wildcard_match(t, p) : wildcard_match(t, p, '*');
        CHECK(vector<int>(got.begin(), got.end()) == br, "t=%s p=%s", t.c_str(), p.c_str());
        cases++;
    }
    printf("Wildcard_Matching OK %lld\n", cases);
}
