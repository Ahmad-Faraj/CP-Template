#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Bitset_Matching.cpp"
#include "common.h"
static Bitset_Matching<70> bm;
bool mt(const string &t, int i, const string &p) {
    if (i + p.size() > t.size()) return false;
    for (size_t j = 0; j < p.size(); j++) if (p[j] != '?' && p[j] != t[i + j]) return false;
    return true;
}
signed main() {
    int cases = 0;
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 3);
        int n = it < 1500 ? rnd(0, 8) : rnd(0, 69);
        string t = rstr(n, k);
        bm.init(t);
        for (int op = 0; op < 20; op++) {
            if (n && rnd(0, 2) == 0) { int i = rnd(0, n - 1); char c = 'a' + rnd(0, k - 1); bm.update(i, c); t[i] = c; }
            string p = rstr(rnd(0, 5), k);
            for (auto &c : p) if (rnd(0, 3) == 0) c = '?';
            vector<int> br;
            for (int i = 0; i <= n; i++) if (mt(t, i, p)) br.push_back(i);
            CHECK(bm.positions(p) == br, "t=%s p=%s", t.c_str(), p.c_str());
            CHECK(bm.count(p) == (int)br.size(), "count");
            auto oc = bm.match(p);
            for (int i = 0; i < 70; i++) CHECK(oc[i] == (find(br.begin(), br.end(), i) != br.end()), "match");
            if (n) {
                int l = rnd(0, n - 1), r = rnd(l, n - 1);
                int c = 0;
                for (int i = l; i + (int)p.size() - 1 <= r; i++) c += mt(t, i, p);
                CHECK(bm.count_in(p, l, r) == c, "count_in t=%s p=%s l=%lld r=%lld got %lld want %lld", t.c_str(), p.c_str(), l, r, (long long)bm.count_in(p, l, r), c);
            }
            cases++;
        }
    }
    printf("Bitset_Matching OK %lld\n", cases);
}
