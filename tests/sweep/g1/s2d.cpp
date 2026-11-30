#include "pre.h"
#include "../../../01_Data_Structures/Static_To_Dynamic.cpp"
#include "post.h"
struct S { vector<ll> v; S() {} S(const vector<ll> &items) : v(items) { sort(v.begin(), v.end()); }
    ll count_le(ll x) const { return upper_bound(v.begin(), v.end(), x) - v.begin(); } ll cnt_mut(ll x) { return count_le(x); } };
signed main() {
    for (cs_ = 0; cs_ < 3000; cs_++) {
        Static_To_Dynamic<ll, S> d; vector<ll> b;
        { ll a = 0; d.for_each([&](const S &s) { a += s.count_le(0); }); CHECK(a == 0); }
        int q = rnd(0, 40);
        for (int i = 0; i < q; i++) { ll x = rnd(-3, 3); d.insert(x); b.push_back(x); CHECK(d.size() == (int)b.size());
            ll y = rnd(-4, 4), a = 0, a2 = 0; const auto &cd = d; cd.for_each([&](const S &s) { a += s.count_le(y); }); d.for_each([&](S &s) { a2 += s.cnt_mut(y); });
            CHECK(a == count_if(b.begin(), b.end(), [&](ll z) { return z <= y; })); CHECK(a2 == a);
            for (int g = 0; g < (int)d.items.size(); g++) CHECK(d.items[g].empty() || (int)d.items[g].size() == (1LL << g)); }
    }
    puts("OK");
}
