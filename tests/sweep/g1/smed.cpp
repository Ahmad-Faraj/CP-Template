#include "pre.h"
#include "../../../01_Data_Structures/Sliding_Median.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        Sliding_Median s; multiset<ll> b; ll R = cs_ % 10 == 0 ? 1000000000000LL : 3;
        for (int st = 0; st < 30; st++) {
            ll x = rnd(-R, R);
            if (b.empty() || rnd(0, 2)) { s.insert(x); b.insert(x); }
            else { if (rnd(0, 1)) x = *next(b.begin(), rnd(0, b.size() - 1)); bool has = b.count(x); CHECK(s.erase(x) == has); if (has) b.erase(b.find(x)); }
            CHECK(s.size() == (int)b.size());
            if (b.empty()) { CHECK(s.cost() == 0); CHECK(s.sum_low() == 0 && s.sum_high() == 0); continue; }
            vector<ll> v(b.begin(), b.end()); ll m = v[(v.size() + 1) / 2 - 1]; CHECK(s.median() == m);
            ll c = 0; for (ll y : v) c += llabs(y - m); CHECK(s.cost() == c);
            ll lo = 0, hi = 0; for (int i = 0; i < (int)v.size(); i++) (i < (int)(v.size() + 1) / 2 ? lo : hi) += v[i];
            CHECK(s.sum_low() == lo && s.sum_high() == hi);
        }
        int n = rnd(0, 9), k = rnd(1, 10); vector<ll> a(n); for (auto &x : a) x = rnd(-3, 3);
        auto M = sliding_medians(a, k), C = sliding_costs(a, k);
        CHECK((int)M.size() == max<int>(0, n - k + 1) && C.size() == M.size());
        for (int i = 0; i + k <= n; i++) { vector<ll> w(a.begin() + i, a.begin() + i + k); sort(w.begin(), w.end()); ll m = w[(k + 1) / 2 - 1]; CHECK(M[i] == m);
            ll c = 0; for (ll y : w) c += llabs(y - m); CHECK(C[i] == c); }
    }
    puts("OK");
}
