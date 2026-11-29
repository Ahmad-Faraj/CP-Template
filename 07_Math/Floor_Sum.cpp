// Floor Sum: sum over i = 0..n-1 of floor((a * i + b) / m), in O(log m) (AtCoder Library).
// Use when: "sum of floor((a*i + b) / m)", lattice points under a line, counting i with
// (a*i + b) mod m in a range, sum of (a*i + b) mod m.
// Usage: floor_sum(n, m, a, b);
//        // sum of (a*i+b) mod m over i < n  =  a*n*(n-1)/2 + b*n - m * floor_sum(n, m, a, b)
//        // count of i < n with (a*i+b) mod m >= c  =  floor_sum(n, m, a, b + m - c)
//        //                                          - floor_sum(n, m, a, b)   (0 <= c <= m)
// Handles: negative a and b (true floor, not truncation), n = 0.
// Time: O(log m)
// Indexing: i runs over 0..n-1
// Note: needs 0 <= n < 2^32 and 1 <= m < 2^32. The answer must fit in ll; intermediates wrap
//       mod 2^64 on purpose, which is fine.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

ull floor_sum_unsigned(ull n, ull m, ull a, ull b) { // any a, b >= 0
    ull ans = 0;
    while (true) {
        if (a >= m) ans += n * (n - 1) / 2 * (a / m), a %= m;
        if (b >= m) ans += n * (b / m), b %= m;
        ull y_max = a * n + b;
        if (y_max < m) break;
        n = y_max / m, b = y_max % m;
        swap(m, a);
    }
    return ans;
}

ll floor_sum(ll n, ll m, ll a, ll b) {
    ull ans = 0;
    if (a < 0) {
        ull a2 = ((a % m) + m) % m;
        ans -= 1ULL * n * (n - 1) / 2 * ((a2 - a) / m);
        a = a2;
    }
    if (b < 0) {
        ull b2 = ((b % m) + m) % m;
        ans -= 1ULL * n * ((b2 - b) / m);
        b = b2;
    }
    return (ll)(ans + floor_sum_unsigned(n, m, a, b));
}
