#include "pre.h"
#include "../../../02_Range_Query/XOR_Segment_Tree.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int k = rnd(0, 4), N = 1 << k; vector<ll> a(N, 0); bool fa = rnd(0, 1); if (fa) for (auto &x : a) x = rnd(-5, 5);
        XOR_Segment_Tree t = fa ? XOR_Segment_Tree(k, a) : XOR_Segment_Tree(k); vector<ll> view = a;
        for (int q = 0; q < 30; q++) {
            int op = rnd(0, 5);
            auto rem = [&](ll x) { vector<ll> nv(N); for (int i = 0; i < N; i++) nv[i] = view[i ^ x]; view = nv; };
            if (op == 0) { ll x = rnd(0, N - 1); t.xor_index(x); rem(x); }
            else if (op == 1 && k) { int j = rnd(0, k - 1); t.swap_blocks(j); rem(1LL << j); }
            else if (op == 2) { int j = rnd(0, k); t.reverse_blocks(j); rem((1LL << j) - 1); }
            else if (op == 3) { int i = rnd(0, N - 1); ll v = rnd(-5, 5); t.set(i, v); view[i] = v; }
            else if (op == 4) { int i = rnd(0, N - 1); ll v = rnd(-5, 5); t.add(i, v); view[i] += v; }
            for (int i = 0; i < N; i++) CHECK(t.get(i) == view[i]);
            int l = rnd(0, N - 1), r = rnd(0, N - 1); if (rnd(0, 6) && l > r) swap(l, r); ll x = rnd(0, N - 1);
            ll s = 0, s2 = 0; for (int i = l; i <= r; i++) s += view[i], s2 += view[i ^ x]; CHECK(t.sum(l, r) == s); CHECK(t.sum(l, r, x) == s2);
        }
        int n = rnd(1, 10), B = rnd(0, 1) ? 30 : 3; vector<ll> b(n); for (auto &x : b) x = rnd(0, (1LL << B) - 1);
        Segment_Tree_Value_Xor v(b, B);
        for (int q = 0; q < 30; q++) {
            int l = rnd(0, n - 1), r = rnd(0, n - 1); if (rnd(0, 6) && l > r) swap(l, r); ll x = rnd(0, (1LL << B) - 1);
            if (rnd(0, 1)) { v.apply_xor(l, r, x); for (int i = l; i <= r; i++) b[i] ^= x; }
            ll s = 0; for (int i = l; i <= r; i++) s += b[i]; CHECK(v.sum(l, r) == s); int i = rnd(0, n - 1); CHECK(v.get(i) == b[i]);
        }
    }
    puts("OK");
}
