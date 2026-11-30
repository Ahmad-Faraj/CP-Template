// Use when: list all 2^k bit strings changing one bit at a time.
// Usage: gray(i) for i in [0, 2^k) (1LL << k for k >= 31); rev_gray(c) = i

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll gray(ll n) { return n ^ (ll)((unsigned long long)n >> 1); }

// Given g, restore n
ll rev_gray(ll g) {
    unsigned long long n = 0;
    for (unsigned long long x = g; x; x >>= 1) n ^= x;
    return (ll)n;
}
