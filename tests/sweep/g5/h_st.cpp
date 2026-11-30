#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Suffix_Tree.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 3), n = it < 2000 ? rnd(0, 9) : rnd(0, 40);
        string s = rstr(n, k);
        if (it % 9 == 0) s = string(n, 'a');
        Suffix_Tree st(s);
        set<string> d; for (int a = 0; a < n; a++) for (int b = a; b < n; b++) d.insert(s.substr(a, b - a + 1));
        CHECK(st.distinct_substrings() == (long long)d.size(), "distinct s=%s", s.c_str());
        int lr = 0; for (auto &x : d) { int c = 0; for (int a = 0; a + (int)x.size() <= n; a++) c += s.compare(a, x.size(), x) == 0; if (c >= 2) lr = max<int>(lr, x.size()); }
        auto [len, pos] = st.longest_repeated();
        if (len) { string x = s.substr(pos, len); int c = 0; for (int a = 0; a + len <= n; a++) c += s.compare(a, len, x) == 0; CHECK(c >= 2, "lr occ"); }
        CHECK(len == lr, "lr s=%s", s.c_str());
        for (int q = 0; q < 15; q++) {
            string p = rstr(rnd(0, 4), k + 1);
            if (rnd(0, 6) == 0) p += '#';
            vector<int> br; for (int a = 0; a < n && a + (int)p.size() <= n; a++) if (s.compare(a, p.size(), p) == 0) br.push_back(a);
            CHECK(st.count(p) == (long long)br.size(), "count s=%s p=%s", s.c_str(), p.c_str());
            auto ps = st.positions(p);
            CHECK(vector<int>(ps.begin(), ps.end()) == br, "positions s=%s p=%s", s.c_str(), p.c_str());
            string t = rstr(rnd(0, 8), k);
            int bl = 0; for (int a = 0; a < (int)t.size(); a++) for (int b = a; b < (int)t.size(); b++) if (d.count(t.substr(a, b - a + 1))) bl = max(bl, b - a + 1);
            auto [L, P2] = Suffix_Tree::lcs(s, t);
            CHECK(L == bl && (L == 0 || t.find(s.substr(P2, L)) != string::npos), "lcs s=%s t=%s got %lld want %lld", s.c_str(), t.c_str(), (long long)L, bl);
        }
        // traversal API
        long long leaves = 0;
        for (auto x : st.order) { if (x != 0) CHECK(st.depth[x] > 0, "depth"); if (st.is_leaf(x)) { leaves++; CHECK(st.leaves[x] == 1, "leaf"); int ss = st.suffix_start(x); CHECK(ss >= 0 && ss <= n, "ss"); } for (auto c : st.children(x)) CHECK(st.p[c] == x, "par"); }
        CHECK(leaves == n + 1, "leafcount");
        cases++;
    }
    printf("Suffix_Tree OK %lld\n", cases);
}
