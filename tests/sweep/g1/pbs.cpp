#include "pre.h"
#include "../../../02_Range_Query/Parallel_Binary_Search.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 7), E = rnd(0, 10), Q = rnd(0, 8);
        vector<pair<int,int>> ev(E + 1); for (int t = 1; t <= E; t++) ev[t] = {rnd(1, n), rnd(1, n)};
        vector<pair<int,int>> qs(Q); for (auto &x : qs) x = {rnd(1, n), rnd(1, n)};
        vector<int> p(n + 1); function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        int last = -1;
        auto ans = parallel_binary_search(Q, E, [&]() { iota(p.begin(), p.end(), 0); last = 0; },
            [&](int t) { CHECK(t == last + 1); last = t; p[f(ev[t].first)] = f(ev[t].second); },
            [&](int i) -> bool { return f(qs[i].first) == f(qs[i].second); });
        CHECK((int)ans.size() == Q);
        for (int i = 0; i < Q; i++) { iota(p.begin(), p.end(), 0); int e = -1;
            for (int t = 0; t <= E; t++) { if (t) p[f(ev[t].first)] = f(ev[t].second); if (f(qs[i].first) == f(qs[i].second)) { e = t; break; } }
            CHECK(ans[i] == e); }
    }
    puts("OK");
}
