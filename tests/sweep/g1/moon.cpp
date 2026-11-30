#include "pre.h"
#include "../../../02_Range_Query/MO_Online.cpp"
#include "post.h"
struct S { vector<ll> &a; vector<int> cnt; ll cur = 0;
    S(vector<ll> &a, int mx) : a(a), cnt(mx + 1) {}
    void add(int i) { if (cnt[a[i]]++ == 0) cur++; } void remove(int i) { CHECK(cnt[a[i]] > 0); if (--cnt[a[i]] == 0) cur--; } ll get() { return cur; } };
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 10), B = rnd(1, n + 1); vector<ll> a(n); for (auto &x : a) x = rnd(0, 3);
        MO_Online<S> mo(n, B, S(a, 3));
        for (int q = 0; q < 30; q++) {
            if (rnd(0, 2) == 0) { int i = rnd(0, n - 1); ll v = rnd(0, 3); mo.update(i, [&] { a[i] = v; }); }
            int l = rnd(0, n - 1), r = rnd(l, n - 1); set<ll> d(a.begin() + l, a.begin() + r + 1);
            CHECK(mo.query(l, r) == (ll)d.size());
        }
    }
    puts("OK");
}
