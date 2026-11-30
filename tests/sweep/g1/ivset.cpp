#include "pre.h"
#include "../../../01_Data_Structures/Interval_Set.cpp"
#include "post.h"
signed main() {
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9); ll init = rnd(-2, 2); Interval_Set s(n, init); vector<ll> a(n + 1, init);
        for (int st = 0; st < 30; st++) {
            int l = rnd(1, n), r = rnd(1, n); if (rnd(0, 5)) { if (l > r) swap(l, r); }
            int op = rnd(0, 6); ll v = rnd(-2, 2);
            if (op == 0) { s.assign(l, r, v); for (int i = l; i <= r; i++) a[i] = v; }
            else if (op == 1) { s.add(l, r, v); for (int i = l; i <= r; i++) a[i] += v; }
            else if (op == 2) CHECK(s.get(l) == a[l]);
            else if (op == 3) { ll x = 0; for (int i = l; i <= r; i++) x += a[i]; CHECK(s.sum(l, r) == x); }
            else if (op == 4) { ll c = 0; for (int i = l; i <= r; i++) c += a[i] == v; CHECK(s.count(l, r, v) == c); }
            else if (op == 5 && l <= r) { vector<ll> b(a.begin() + l, a.begin() + r + 1); sort(b.begin(), b.end());
                int k = rnd(1, b.size()); CHECK(s.kth(l, r, k) == b[k - 1]); CHECK(s.kth(l, r, b.size() + 1) == LLONG_MAX); }
            else if (op == 6) { vector<ll> got; ll prev = l - 1;
                s.for_each_run(l, r, [&](ll f, ll t, ll x) { CHECK(f == prev + 1 && f <= t); for (ll i = f; i <= t; i++) got.push_back(x); prev = t; });
                if (l <= r) { CHECK(prev == r); CHECK(got == vector<ll>(a.begin() + l, a.begin() + r + 1)); } else CHECK(got.empty()); }
            int runs = 1; for (int i = 2; i <= n; i++) runs += 0; (void)runs;
            CHECK(s.run_count() >= 1 && s.run_count() <= n);
        }
    }
    { ll N = 1000000000000000000LL; Interval_Set s(N, 1); s.assign(N, N, 5); s.assign(1, 1, 7); CHECK(s.get(N) == 5); CHECK(s.get(N - 1) == 1);
      CHECK(s.count(1, N, 1) == N - 2); s.add(2, N - 1, -1); CHECK(s.sum(1, N) == 12); CHECK(s.kth(1, N, N) == 7); }
    puts("OK");
}
