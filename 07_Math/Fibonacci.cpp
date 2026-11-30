// Use when:
//   - F(n) mod m for huge n, or tilings of a 2 x n board with dominoes (= F(n + 1))
//   - any recurrence f(n) = a f(n-1) + b f(n-2): matpow(matrix{{{a, b}, {1, 0}}}, n, m)
// Note: F(0) = 0, F(1) = 1. fibonacci(n, m) is the O(n) loop, for checking only.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll fibonacci(ll n, ll m = 1e9 + 7) { // F(n) mod m by an O(n) loop
    ll a = 0, b = 1 % m;
    for (ll i = 0; i < n; i++) {
        ll tmp = ((__int128)a + b) % m;
        a = b;
        b = tmp;
    }
    return a;
}

struct matrix {
    ll mat[2][2];
};

matrix mul(const matrix &a, const matrix &b, ll m) { // a * b mod m
    matrix c;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) {
            __int128 s = 0;
            for (int k = 0; k < 2; k++) s += (__int128)a.mat[i][k] * b.mat[k][j];
            c.mat[i][j] = s % m;
        }
    return c;
}

matrix matpow(matrix base, ll n, ll m) { // entries of base must be in [0, m)
    matrix ans{{{1 % m, 0}, {0, 1 % m}}};
    while (n) {
        if (n & 1) ans = mul(ans, base, m);
        base = mul(base, base, m);
        n >>= 1;
    }
    return ans;
}

ll fib(ll n, ll m = 1e9 + 7) { // F(n) mod m, O(log n)
    matrix base{{{1 % m, 1 % m}, {1 % m, 0}}};
    return matpow(base, n, m).mat[0][1];
}

// returns {F(n), F(n+1)} mod m
pair<ll, ll> fib_pair(ll n, ll m = 1e9 + 7) {
    if (n == 0) return {0, 1 % m};
    auto p = fib_pair(n >> 1, m);
    ll c = (__int128)p.first * ((2 * (__int128)p.second - p.first + m) % m) % m;
    ll d = ((__int128)p.first * p.first + (__int128)p.second * p.second) % m;
    if (n & 1) return {d, (ll)(((__int128)c + d) % m)};
    return {c, d};
}
