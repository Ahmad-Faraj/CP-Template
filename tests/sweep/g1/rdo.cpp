#include "pre.h"
#include "../../../02_Range_Query/Range_Distinct_Online.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 10); vector<ll> a(n); for (auto &x : a) x = rnd(0, 3) ? rnd(-2, 2) : (rnd(0, 1) ? (ll)1e18 : -(ll)1e18);
        Range_Distinct_Online rd(a);
        for (int l = 1; l <= n; l++) for (int r = l - 1; r <= n; r++) { set<ll> s(a.begin() + l - 1, a.begin() + max(r, l - 1)); CHECK(rd.count(l, r) == (ll)s.size()); }
    }
    puts("OK");
}
