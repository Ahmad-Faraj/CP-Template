#include "pre.h"
#include "../../../01_Data_Structures/KD_Tree.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        ll C = cs_ % 7 == 0 ? 1000000000 : 3; bool big = C > 3;
        auto rc = [&]() { return big ? (rnd(0, 1) ? C : -C) * (rnd(0,3)?1:0) + (rnd(0,1)? 0 : rnd(-3,3)) * 0 : rnd(-C, C); };
        int n0 = rnd(0, 6); vector<array<ll, 3>> init; vector<array<ll, 3>> P;
        for (int i = 0; i < n0; i++) { init.push_back({rc(), rc(), rnd(-3, 3)}); P.push_back(init.back()); }
        KD_Tree kd = rnd(0, 1) || n0 ? KD_Tree(init) : KD_Tree();
        if (!n0) P.clear();
        for (int st = 0; st < 25; st++) {
            int op = rnd(0, 3);
            if (op == 0) { ll x = rc(), y = rc(), w = rnd(-3, 3); int id = kd.insert(x, y, w); CHECK(id == (int)P.size()); P.push_back({x, y, w}); }
            CHECK(kd.size() == (int)P.size());
            ll x = rc(), y = rc(); int skip = rnd(-1, (int)P.size());
            vector<pair<ll, int>> all; for (int i = 0; i < (int)P.size(); i++) if (i != skip) all.push_back({(P[i][0]-x)*(P[i][0]-x)+(P[i][1]-y)*(P[i][1]-y), i});
            sort(all.begin(), all.end());
            auto nr = kd.nearest(x, y, skip);
            if (all.empty()) CHECK(nr == make_pair((ll)LLONG_MAX, (int)-1)); else { CHECK(nr.first == all[0].first); CHECK(nr.second != skip); auto p = P[nr.second]; CHECK((p[0]-x)*(p[0]-x)+(p[1]-y)*(p[1]-y) == nr.first); }
            int k = rnd(0, 8); auto kn = kd.k_nearest(x, y, k, skip);
            CHECK((int)kn.size() == min<int>(k, all.size()));
            for (int i = 0; i < (int)kn.size(); i++) { CHECK(kn[i].first == all[i].first); auto p = P[kn[i].second]; CHECK((p[0]-x)*(p[0]-x)+(p[1]-y)*(p[1]-y) == kn[i].first); CHECK(kn[i].second != skip); }
            set<int> ids; for (auto [d, i] : kn) ids.insert(i); CHECK(ids.size() == kn.size());
            ll x1 = rc(), x2 = rc(), y1 = rc(), y2 = rc(); if (rnd(0, 4)) { if (x1 > x2) swap(x1, x2); if (y1 > y2) swap(y1, y2); }
            ll c = 0, s = 0; for (auto &p : P) if (x1 <= p[0] && p[0] <= x2 && y1 <= p[1] && p[1] <= y2) c++, s += p[2];
            auto rr = kd.rect(x1, x2, y1, y2); CHECK(rr.first == c && rr.second == s);
            for (int i = 0; i < (int)P.size(); i++) CHECK(kd.pts[i].x == P[i][0] && kd.pts[i].y == P[i][1] && kd.pts[i].w == P[i][2] && kd.pts[i].id == i);
        }
    }
    puts("OK");
}
