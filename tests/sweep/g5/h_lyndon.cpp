#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Lyndon.cpp"
#include "common.h"
bool lyn(const string &w) { for (size_t i = 1; i < w.size(); i++) if (!(w < w.substr(i) + w.substr(0, i)) || !(w < w.substr(i))) return false; return !w.empty(); }
signed main() {
    int cases = 0;
    for (int it = 0; it < 5000; it++) {
        int k = rnd(1, 3);
        string s = rstr(rnd(0, 10), k);
        if (it % 13 == 0) for (auto &c : s) if (rnd(0,1)) c = (char)rnd(1, 127);
        auto f = lyndon_factorization(s);
        auto w = lyndon_words(s);
        string cat; int pos = 0;
        for (size_t i = 0; i < f.size(); i++) {
            CHECK(f[i].first == pos, "start"); pos += f[i].second;
            CHECK(w[i] == s.substr(f[i].first, f[i].second), "words");
            CHECK(lyn(w[i]), "lyndon s=%s", s.c_str());
            if (i) CHECK(!(w[i - 1] < w[i]), "nonincreasing");
            cat += w[i];
        }
        CHECK(cat == s, "concat");
        int r = min_rotation(s), br = 0;
        string best = s;
        for (int i = 0; i < (int)s.size(); i++) { string x = s.substr(i) + s.substr(0, i); if (x < best) best = x, br = i; }
        CHECK(r == br, "minrot s=%s got %lld want %lld", s.c_str(), (long long)r, br);
        cases++;
    }
    printf("Lyndon OK %lld\n", cases);
}
