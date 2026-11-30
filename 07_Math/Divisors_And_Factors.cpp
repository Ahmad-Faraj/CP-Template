// Use when:
//   - factor a few numbers up to ~1e13 (for many n <= 1e7, use Sieve / Linear_Sieve)
//   - list every divisor d of n (loop over divisors for gcd / lcm counting)
//   - sum of sigma(i) for i <= n: get_sum_div(n)
// Note: n >= 1; get_sum_div overflows past n ~ 3e9.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> prime_factorization(ll n) { // with repetition, ascending
    vector<ll> factors;
    while (n % 2 == 0) factors.push_back(2), n /= 2;
    for (ll i = 3; i <= n / i; i += 2)
        while (n % i == 0) factors.push_back(i), n /= i;
    if (n > 2) factors.push_back(n);
    return factors;
}

vector<pair<ll, int>> get_factors(ll n) { // (prime, exponent), ascending
    vector<pair<ll, int>> factors;
    for (ll i = 2, d = 1; i <= n / i; i += d, d = 2)
        if (n % i == 0) {
            factors.push_back({i, 0});
            while (n % i == 0) n /= i, factors.back().second++;
        }
    if (n != 1) factors.push_back({n, 1});
    return factors;
}

vector<ll> get_divisors(ll n) { // ascending
    vector<ll> divs;
    for (ll i = 1; i <= n / i; i++)
        if (n % i == 0) {
            divs.push_back(i);
            if (i != n / i) divs.push_back(n / i);
        }
    sort(divs.begin(), divs.end());
    return divs;
}

ll count_divisors(ll n) { // number of divisors of n
    ll cnt = 0;
    for (ll i = 1; i <= n / i; i++)
        if (n % i == 0) cnt += (n / i == i) ? 1 : 2;
    return cnt;
}

ll get_sum_div(ll x) { // sum of sigma(i) over i = 1..x
    ll ans = 0;
    for (ll left = 1, right; left <= x; left = right + 1) {
        right = x / (x / left);
        ans += (x / left) * ((left + right) * (right - left + 1) / 2);
    }
    return ans;
}
