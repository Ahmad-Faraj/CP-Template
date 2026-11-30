#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Hashing_Updates_Reverse.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 3), n = rnd(1, 9);
        string s = rstr(n, k);
        if (it % 5 == 0) for (auto &c : s) if (rnd(0, 1)) c = (char)rnd(-128, 127);
        Hashing_Updates_Reverse H(s);
        for (int op = 0; op < 30; op++) {
            if (rnd(0, 2) == 0) { int i = rnd(0, n - 1); char c = rnd(0, 4) ? 'a' + rnd(0, k - 1) : (char)rnd(-128, 127); H.update(i, c); s[i] = c; }
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            string sub = s.substr(l, r - l + 1), rv(sub.rbegin(), sub.rend());
            CHECK(H.is_palindrome(l, r) == (sub == rv), "pal");
            int l2 = rnd(0, n - 1), r2 = rnd(l2, n - 1);
            CHECK(H.equal(l, r, l2, r2) == (sub == s.substr(l2, r2 - l2 + 1)), "eq");
            // rev_hash of [l,r] equals get_hash of a range holding the reversed text, if any
            for (int a = 0; a + (r - l) < n; a++) if (s.substr(a, r - l + 1) == rv) CHECK(H.get_hash(a, a + r - l) == H.rev_hash(l, r), "rev");
            cases++;
        }
    }
    { Hashing_Updates_Reverse H(""); }
    printf("Hashing_Updates_Reverse OK %lld\n", cases);
}
