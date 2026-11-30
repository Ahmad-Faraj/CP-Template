#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/KMP_Automaton.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 3);
        string p = rstr(rnd(1, 5), k);
        KMP_Automaton<3, 'a'> A(p);
        int m = p.size();
        // next(): state = longest prefix of p that is suffix of read text
        string t = rstr(rnd(0, 12), 3);
        int st = 0;
        for (size_t i = 0; i < t.size(); i++) {
            st = A.next(st, t[i]);
            string r = t.substr(0, i + 1); int want = 0;
            for (int L = min<int>(m, r.size()); L >= 0; L--) if (r.substr(r.size() - L) == p.substr(0, L)) { want = L; break; }
            CHECK(st == want && A.aut[want == st ? st : 0][0] >= 0, "p=%s t=%s", p.c_str(), t.c_str());
        }
        int n = rnd(0, 7);
        for (long long mod : {1000000007LL, 1LL, 2LL, 7LL}) {
            long long br = 0, tot = 1; for (int i = 0; i < n; i++) tot *= 3;
            for (long long x = 0; x < tot; x++) { string w; long long y = x; for (int i = 0; i < n; i++) w += 'a' + y % 3, y /= 3; br += w.find(p) == string::npos; }
            CHECK(A.count_avoiding(n, mod) == br % mod, "avoid p=%s n=%lld mod=%lld", p.c_str(), n, mod);
        }
        cases++;
    }
    KMP_Automaton<> B("abab"); CHECK(B.next(4, 'a') == 3, "border");
    CHECK(B.count_avoiding(0) == 1, "n0");
    printf("KMP_Automaton OK %lld\n", cases);
}
