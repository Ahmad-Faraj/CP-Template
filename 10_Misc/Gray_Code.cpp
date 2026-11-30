// Use when:
//   - visit all subsets adding or removing one item per step
//   - "print all k-bit strings so that consecutive ones differ in exactly one bit"
// Note: k >= 31: write the loop bound as 1LL << k.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns the n-th code
ll gray(ll n) { return n ^ (ll)((unsigned long long)n >> 1); }

// Given g, restore n
ll rev_gray(ll g) {
    unsigned long long n = 0;
    for (unsigned long long x = g; x; x >>= 1) n ^= x;
    return (ll)n;
}
