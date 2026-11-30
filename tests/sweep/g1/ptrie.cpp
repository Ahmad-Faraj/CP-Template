#include "pre.h"
#include "../../../01_Data_Structures/Persistent_Trie.cpp"
#include "post.h"
template <int B> void test(ll V) {
    for (int it = 0; it < 2000; it++, cs_++) {
        Persistent_Trie<B> t; int n = rnd(0, 8); vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) { a[i] = rnd(0, 1) ? rnd(0, 7 < V ? 7 : V) : rnd(0, V); CHECK(t.push(a[i]) == i); }
        for (int l = 1; l <= n; l++) for (int r = l; r <= n; r++) {
            ll x = rnd(0, 1) ? rnd(0, min<ll>(7, V)) : rnd(0, V), k = rnd(0, 2) ? rnd(0, 9) : rnd(0, V); if (rnd(0, 9) == 0) k = V + 1;
            ll mx = 0, mn = LLONG_MAX; int cl = 0; vector<ll> s;
            for (int i = l; i <= r; i++) { mx = max(mx, a[i] ^ x); mn = min(mn, a[i] ^ x); cl += (a[i] ^ x) < k; s.push_back(a[i]); }
            sort(s.begin(), s.end());
            CHECK(t.max_xor(l - 1, r, x) == mx); CHECK(t.min_xor(l - 1, r, x) == mn); CHECK(t.count_less(l - 1, r, x, k) == cl);
            int kk = rnd(1, s.size()); CHECK(t.kth(l - 1, r, kk) == s[kk - 1]);
        }
        // empty range count
        CHECK(t.count_less(0, 0, 0, 5) == 0);
        // branching
        if (n) { int ver = rnd(0, n); ll x = rnd(0, V); int nv = t.insert(ver, x); vector<ll> s(a.begin() + 1, a.begin() + 1 + ver); s.push_back(x); sort(s.begin(), s.end());
            for (int kk = 1; kk <= (int)s.size(); kk++) CHECK(t.kth(0, nv, kk) == s[kk - 1]); }
    }
}
signed main() { test<3>(7); test<1>(1); test<30>((1LL << 30) - 1); test<62>((1LL << 62) - 1); test<4>(15); puts("OK"); }
