// Use when:
//   - bitmask states: "is item i in the set", add / remove / flip item i
//   - number of items in a mask (popcount)
// Note: helpers return the new mask (m is not changed in place); bit i >= 31 needs a ll mask.

#include <bits/stdc++.h>
using namespace std;

// each returns the new mask; check_bit -> bit i (0/1); count_bits = number of 1 bits;
// count_zero_bits = number of 0 bits among all 8 * sizeof(T) bits
template <class T> T set_bit(T n, int i) { return n | (T(1) << i); }
template <class T> T clear_bit(T n, int i) { return n & ~(T(1) << i); }
template <class T> T toggle_bit(T n, int i) { return n ^ (T(1) << i); }
template <class T> bool check_bit(T n, int i) { return (n >> i) & 1; }
template <class T> int count_bits(T n) { return __builtin_popcountll((make_unsigned_t<T>)n); }
template <class T> int count_zero_bits(T n) { return (int)sizeof(T) * 8 - count_bits(n); }
