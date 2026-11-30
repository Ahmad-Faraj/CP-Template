// Use when: set / clear / toggle / test bit i, popcount.
// Usage: m = set_bit(m, i); check_bit(m, i); count_bits(m); count_zero_bits(m) (over 32 / 64)
// Note: bit i >= 31 needs a long long mask.

#include <bits/stdc++.h>
using namespace std;

template <class T> T set_bit(T n, int i) { return n | (T(1) << i); }
template <class T> T clear_bit(T n, int i) { return n & ~(T(1) << i); }
template <class T> T toggle_bit(T n, int i) { return n ^ (T(1) << i); }
template <class T> bool check_bit(T n, int i) { return (n >> i) & 1; }
template <class T> int count_bits(T n) { return __builtin_popcountll((make_unsigned_t<T>)n); }
template <class T> int count_zero_bits(T n) { return (int)sizeof(T) * 8 - count_bits(n); }
