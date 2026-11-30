#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/String_Period_Tools.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 5000; it++) {
        int k = rnd(1, 3), n = rnd(1, 12);
        string s = rstr(n, k);
        if (it % 4 == 0) { string b = rstr(rnd(1, 3), k); s = ""; while ((int)s.size() < n) s += b; n = s.size(); }
        String_Period_Tools P(s);
        auto isp = [&](const string &x, int p) { for (size_t i = 0; i + p < x.size(); i++) if (x[i] != x[i + p]) return false; return true; };
        vector<int> per; for (int p = 1; p <= n; p++) if (isp(s, p)) per.push_back(p);
        CHECK(P.periods() == per, "periods s=%s", s.c_str());
        CHECK(P.min_period() == per[0], "minp");
        int rt = n; for (int d = 1; d <= n; d++) if (n % d == 0 && isp(s, d)) { rt = d; break; }
        CHECK(P.root() == rt, "root");
        set<string> rots; for (int i = 0; i < n; i++) rots.insert(s.substr(i) + s.substr(0, i));
        CHECK(P.distinct_rotations() == (int)rots.size(), "rot");
        for (int kk = 0; kk <= n + 1; kk++) {
            bool br = kk >= 1 && n % kk == 0 && isp(s, n / kk);
            CHECK(P.is_repeated(kk) == br, "rep s=%s k=%lld", s.c_str(), kk);
        }
        for (int i = 0; i < n; i++) {
            string x = s.substr(0, i + 1);
            int pp = 0; for (int p = 1; ; p++) if (isp(x, p)) { pp = p; break; }
            CHECK(P.prefix_period(i) == pp, "pp");
            int pw = 1; for (int kk = 1; kk <= i + 1; kk++) if ((i + 1) % kk == 0 && isp(x, (i + 1) / kk)) pw = kk;
            CHECK(P.prefix_power(i) == pw, "ppow s=%s i=%lld", s.c_str(), i);
        }
        auto rl = run_length(s); string back; for (auto [c, l] : rl) back += string(l, c);
        CHECK(back == s, "rl");
        for (size_t i = 1; i < rl.size(); i++) CHECK(rl[i].first != rl[i - 1].first, "rl adj");
        vector<int> v(s.begin(), s.end()); String_Period_Tools Q(v); CHECK(Q.periods() == per, "vec");
        cases++;
    }
    CHECK(run_length(string()).empty(), "rl0");
    printf("String_Period_Tools OK %lld\n", cases);
}
