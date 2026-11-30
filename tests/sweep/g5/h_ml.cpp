#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Main_Lorentz.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 5000; it++) {
        int k = rnd(1, 3), n = it < 4000 ? rnd(0, 10) : rnd(0, 40);
        string s = rstr(n, k);
        if (it % 9 == 0) s = string(n, 'a');
        set<pair<int,int>> br;
        for (int i = 0; i < n; i++) for (int h = 1; i + 2 * h <= n; h++) if (s.substr(i, h) == s.substr(i + h, h)) br.insert({i, h});
        set<pair<int,int>> got; long long cnt = 0;
        for (auto [lo, hi, half] : tandem_repeats(s)) for (int i = lo; i <= hi; i++) got.insert({i, half}), cnt++;
        CHECK(got == br && cnt == (long long)br.size(), "s=%s cnt=%lld want %zu", s.c_str(), cnt, br.size());
        cases++;
    }
    printf("Main_Lorentz OK %lld\n", cases);
}
