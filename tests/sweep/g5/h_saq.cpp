#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Suffix_Array_Queries.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    {
        string bytes{char(127), char(128), char(255)};
        Suffix_Array_Queries s(bytes);
        CHECK(s.compare(0, 0, 1, 1) == -1, "unsigned byte ordering at 127/128");
        CHECK(s.compare(1, 1, 2, 2) == -1, "unsigned byte ordering at 128/255");
        cases++;
    }
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 3), n = it < 2000 ? rnd(1, 9) : rnd(1, 40);
        string s = rstr(n, k);
        if (it % 9 == 0) s = string(n, 'a');
        if (it % 13 == 0) for (auto &c : s) if (rnd(0, 1)) c = (char)rnd(-128, 127);
        Suffix_Array_Queries S(s);
        vector<int> sa(n); iota(sa.begin(), sa.end(), 0);
        sort(sa.begin(), sa.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        CHECK(vector<int>(S.sa.begin(), S.sa.end()) == sa, "sa s=%s", s.c_str());
        auto lcpb = [&](int a, int b) { int h = 0; while (a + h < n && b + h < n && s[a + h] == s[b + h]) h++; return h; };
        CHECK(S.lcp[0] == 0, "lcp0");
        for (int i = 1; i < n; i++) CHECK(S.lcp[i] == lcpb(sa[i - 1], sa[i]), "lcp");
        for (int i = 0; i < n; i++) CHECK(S.rnk[sa[i]] == i, "rnk");
        set<string> d; for (int a = 0; a < n; a++) for (int b = a; b < n; b++) d.insert(s.substr(a, b - a + 1));
        CHECK(S.distinct() == (long long)d.size(), "distinct");
        vector<string> dv(d.begin(), d.end());
        for (long long kk = 0; kk <= (long long)dv.size() + 1; kk++) {
            auto [st, ln] = S.kth_distinct(kk);
            if (kk < 1 || kk > (long long)dv.size()) CHECK(st == -1 && ln == 0, "kth none");
            else CHECK(s.substr(st, ln) == dv[kk - 1], "kth s=%s k=%lld", s.c_str(), kk);
        }
        for (int q = 0; q < 30; q++) {
            int i = rnd(0, n - 1), j = rnd(0, n - 1);
            CHECK(S.lcp_suffix(i, j) == lcpb(i, j), "lcp_suffix");
            int l1 = rnd(0, n - 1), r1 = rnd(l1, n - 1), l2 = rnd(0, n - 1), r2 = rnd(l2, n - 1);
            string A = s.substr(l1, r1 - l1 + 1), B = s.substr(l2, r2 - l2 + 1);
            int h = 0; while (h < (int)min(A.size(), B.size()) && A[h] == B[h]) h++;
            CHECK(S.lcp_sub(l1, r1, l2, r2) == h, "lcp_sub");
            int cmp = A < B ? -1 : (A == B ? 0 : 1);
            CHECK(S.compare(l1, r1, l2, r2) == cmp, "compare");
            int occ = 0; for (int a = 0; a + (int)A.size() <= n; a++) occ += s.compare(a, A.size(), A) == 0;
            CHECK(S.occurrences(l1, r1) == occ, "occ");
            auto [lo, hi] = S.rank_range(l1, r1);
            for (int x = 0; x < n; x++) CHECK((x >= lo && x <= hi) == (s.compare(sa[x], A.size(), A) == 0), "rank_range");
            string p = rstr(rnd(0, 4), k);
            int pc = 0; for (int a = 0; a + (int)p.size() <= n && a < n; a++) pc += s.compare(a, p.size(), p) == 0;
            CHECK(S.count(p) == pc, "count s=%s p=%s got %lld want %lld", s.c_str(), p.c_str(), (long long)S.count(p), pc);
            CHECK(S.count(A) == occ, "count A");
        }
        cases++;
    }
    { Suffix_Array_Queries S(""); CHECK(S.distinct() == 0 && S.kth_distinct(1).first == -1, "empty"); }
    printf("Suffix_Array_Queries OK %lld\n", cases);
}
