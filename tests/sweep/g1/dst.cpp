#include "pre.h"
#include "../../../01_Data_Structures/Disjoint_Sparse_Table.cpp"
#include "post.h"
signed main() {
    { vector<ll> e; Disjoint_Sparse_Table<ll> st(e, [](ll a, ll b) { return a + b; }); }
    for (cs_ = 0; cs_ < 5000; cs_++) {
        int n = rnd(1, cs_ < 4000 ? 9 : 70);
        vector<string> a(n); vector<ll> b(n);
        for (int i = 0; i < n; i++) a[i] = string(1, 'a' + rnd(0, 2)), b[i] = rnd(-1000000000000000000LL, 1000000000000000000LL) / 4;
        Disjoint_Sparse_Table<string> st(a, [](string x, string y) { return x + y; });
        auto f = [](ll x, ll y) { return x * 31 + y; }; // non-commutative, wraps -> use unsigned semantics
        auto g = [](ll x, ll y) { return (ll)((unsigned long long)x + (unsigned long long)y); };
        Disjoint_Sparse_Table<ll, decltype(g)> s2(b, g);
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
            string w; for (int i = l; i <= r; i++) w += a[i];
            CHECK(st.query(l, r) == w);
            ll v = b[l]; for (int i = l + 1; i <= r; i++) v = g(v, b[i]);
            CHECK(s2.query(l, r) == v);
        }
        (void)f;
    }
    puts("OK");
}
