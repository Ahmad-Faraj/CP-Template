#include "pre.h"
#include "../../../01_Data_Structures/Hash_Map.cpp"
#include "post.h"
signed main() {
    ll special[] = {0, -1, 1, LLONG_MIN, LLONG_MAX, (ll)1e18, -(ll)1e18};
    for (cs_ = 0; cs_ < 2000; cs_++) {
        Fast_Map<ll, int> fm; Fast_Set<ll> fs; Safe_Map<pair<ll, ll>, int> sm; Safe_Set<ll> ss; Safe_Map<ll, int> tm;
        tune(tm, rnd(0, 100)); tune(ss, 10);
        map<ll, int> bm; set<ll> bs; map<pair<ll, ll>, int> bp;
        int q = rnd(0, 60);
        for (int i = 0; i < q; i++) {
            ll x = rnd(0, 3) ? rnd(-5, 5) : special[rnd(0, 6)]; ll y = rnd(-2, 2);
            int op = rnd(0, 3);
            if (op == 0) { fm[x]++; bm[x]++; tm[x]++; sm[{x, y}]++; bp[{x, y}]++; }
            else if (op == 1) { fs.insert(x); ss.insert(x); bs.insert(x); }
            else if (op == 2) { fs.erase(x); ss.erase(x); bs.erase(x); fm.erase(x); tm.erase(x); bm.erase(x); sm.erase({x, y}); bp.erase({x, y}); }
            CHECK((fm.find(x) != fm.end()) == bm.count(x)); CHECK((tm.find(x) != tm.end()) == bm.count(x));
            if (bm.count(x)) CHECK(fm.find(x)->second == bm[x] && tm[x] == bm[x]);
            CHECK((fs.find(x) != fs.end()) == bs.count(x)); CHECK(ss.count(x) == bs.count(x));
            CHECK(sm.count({x, y}) == bp.count({x, y}));
        }
        CHECK(fm.size() == bm.size()); CHECK(tm.size() == bm.size()); CHECK(fs.size() == bs.size()); CHECK(ss.size() == bs.size()); CHECK(sm.size() == bp.size());
        for (auto [k, v] : bp) CHECK(sm[k] == v);
    }
    // int keys and pair<int,int> (int is ll here), unsigned
    Safe_Map<pair<int, int>, int> p2; p2[{1, 2}] = 3; CHECK(p2[{1, 2}] == 3);
    Fast_Map<unsigned long long, int> u; u[~0ULL] = 1; CHECK(u[~0ULL] == 1);
    puts("OK");
}
