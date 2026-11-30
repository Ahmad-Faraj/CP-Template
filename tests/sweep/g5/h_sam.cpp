#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Suffix_Automaton.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 3), n = it < 2000 ? rnd(0, 9) : rnd(0, 30);
        string s = rstr(n, k);
        if (it % 9 == 0) s = string(n, 'a');
        Suffix_Automaton<3, 'a'> A(s);
        Suffix_Automaton<3, 'a'> B; for (char c : s) B.extend(c); B.prepare();
        set<string> d; vector<string> all;
        for (int a = 0; a < n; a++) for (int b = a; b < n; b++) d.insert(s.substr(a, b - a + 1)), all.push_back(s.substr(a, b - a + 1));
        sort(all.begin(), all.end());
        vector<string> dv(d.begin(), d.end());
        for (auto *S : {&A, &B}) {
            CHECK(S->distinct_substrings() == (long long)d.size(), "distinct");
            for (long long kk = 0; kk <= (long long)dv.size() + 1; kk++) {
                string want = kk >= 1 && kk <= (long long)dv.size() ? dv[kk - 1] : "";
                CHECK(S->kth(kk, true) == want, "kth s=%s k=%lld", s.c_str(), kk);
            }
            for (long long kk = 0; kk <= (long long)all.size() + 1; kk++) {
                string want = kk >= 1 && kk <= (long long)all.size() ? all[kk - 1] : "";
                CHECK(S->kth(kk, false) == want, "kth all s=%s k=%lld", s.c_str(), kk);
            }
            for (int q = 0; q < 15; q++) {
                string p = rstr(rnd(0, 4), k + 1);   // 'd' is outside K=3
                if (rnd(0, 5) == 0) p += 'A';
                int occ = 0, first = -1;
                for (int a = 0; a + (int)p.size() <= n; a++) if (s.compare(a, p.size(), p) == 0) { occ++; if (first < 0) first = a; }
                bool sub = s.find(p) != string::npos;
                CHECK(S->is_substring(p) == sub, "is_sub");
                CHECK(S->occurrences(p) == (p.empty() ? 0 : occ), "occ s=%s p=%s", s.c_str(), p.c_str());
                CHECK(S->first_occurrence(p) == (sub ? (long long)s.find(p) : -1), "first s=%s p=%s", s.c_str(), p.c_str());
                string t = rstr(rnd(0, 8), k + 1);
                int bl = 0; for (int a = 0; a < (int)t.size(); a++) for (int b = a; b < (int)t.size(); b++) if (d.count(t.substr(a, b - a + 1))) bl = max(bl, b - a + 1);
                auto [len, pos] = S->lcs(t);
                CHECK(len == bl && (len == 0 || d.count(t.substr(pos, len))), "lcs s=%s t=%s", s.c_str(), t.c_str());
            }
        }
        cases++;
    }
    printf("Suffix_Automaton OK %lld\n", cases);
}
