// Use when: sum_{i=0..n-1} floor((a*i + b) / m), lattice points under a line.
// Usage: sum of (a*i + b) mod m over i < n = a*n*(n-1)/2 + b*n - m * floor_sum(n, m, a, b)
// Note: 0 <= n < 2^32 and 1 <= m < 2^32; negative a, b are fine (true floor).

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
