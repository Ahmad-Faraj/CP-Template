// Use when: phi(n) = #i in [1, n] with gcd(i, n) = 1, for one n up to 9e18 or every n <= MAX.
// Usage: phi(n);  phi_sieve(MAX)[i] = phi(i), i = 0..MAX
// Note: a^k = a^(k mod phi(m)) (mod m) only when gcd(a, m) = 1.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll phi(ll n) {
    ll result = n;
    for (ll i = 2; i <= n / i; i++) {
        if (n % i == 0) {
            while (n % i == 0) n /= i;
            result -= result / i;
        }
    }
    if (n > 1) result -= result / n;
    return result;
}

vector<ll> phi_sieve(int MAX) {
    vector<ll> phi(MAX + 1);
    iota(phi.begin(), phi.end(), 0);
    for (int i = 2; i <= MAX; i++) {
        if (phi[i] == i) {
            for (int j = i; j <= MAX; j += i) phi[j] -= phi[j] / i;
        }
    }
    return phi;
}
