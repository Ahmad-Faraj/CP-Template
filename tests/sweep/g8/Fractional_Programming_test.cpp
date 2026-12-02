#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "10_Misc/Fractional_Programming.cpp"
mt19937 rng(8);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
signed main() {
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 9), k = rnd(1, n);
        vector<ll> a(n), b(n);
        for (int i = 0; i < n; i++)
            a[i] = rnd(-1000000000, 1000000000), b[i] = rnd(1, rnd(0, 1) ? 5 : 1000000000);
        double best = -1e30;
        for (int m = 0; m < (1 << n); m++)
            if (__builtin_popcountll(m) == k) {
                long double A = 0, B = 0;
                for (int i = 0; i < n; i++)
                    if (m >> i & 1) A += a[i], B += b[i];
                best = max(best, (double)(A / B));
            }
        double r = best_ratio_k(a, b, k);
        assert(fabs(r - best) <= 1e-6 * max(1.0, fabs(best)));
    }
    puts("Fractional_Programming OK");
}
