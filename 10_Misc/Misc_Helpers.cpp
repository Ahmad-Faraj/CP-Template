// Use when: sum of 1..n / odds / evens in O(1), floor(log_b a), substring test.
// Usage: sumall(n); sumodd(n); sumeven(n); log_floor(a, b) exact; get_log(a, b) is a double
// Note: sumall fits for n <= 4.29e9 (sumodd / sumeven to 6.07e9). issubstring is O(|a| |b|).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool issubstring(const string &s1, const string &s2) { return s2.find(s1) != string::npos; }

ll sumall(ll x) { return x % 2 == 0 ? x / 2 * (x + 1) : (x + 1) / 2 * x; }

ll sumodd(ll x) { // 1 + 3 + 5 + ... (odd numbers <= x)
    ll res = (x + 1) / 2;
    return res * res;
}

ll sumeven(ll x) { // 2 + 4 + 6 + ... (even numbers <= x)
    ll m = x / 2;
    return m * (m + 1);
}

// get logb(a)
double get_log(ll a, ll b) { return log(a) / log(b); }

int log_floor(ll a, ll b) { // largest k with b^k <= a; a >= 1, b >= 2
    int k = 0;
    while (a >= b) a /= b, k++;
    return k;
}
