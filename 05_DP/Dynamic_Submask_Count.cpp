// Use when:
//   - updates mixed with queries "how many stored a have a & q == a" (or a & q == q)
//   - SOS DP would be offline only
// Note: erase(x) only for x that is stored.
// Time: O(2^(B/2)) per op · memory 2^(B+1) ll (B = 20: 16 MB), keep B <= 22

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Dynamic_Submask_Count {
    int B, lo_bits, lo_mask;
    vector<ll> sub_t, sup_t; // index (high part << lo_bits) | low part

    // sub_t[h][L] = #a with high(a) == h and low(a) subset of L
    // sup_t[h][L] = #a with high(a) == h and low(a) superset of L
    Dynamic_Submask_Count(int B) : B(B), lo_bits(B / 2), lo_mask((1 << (B / 2)) - 1),
                                   sub_t(1LL << B, 0), sup_t(1LL << B, 0) {}

    void insert(int x, ll c = 1) {   // adds c copies of x
        int h = x >> lo_bits, l = x & lo_mask, base = h << lo_bits;
        int comp = lo_mask ^ l;
        for (int s = comp;; s = (s - 1) & comp) { // supersets of l inside the low half
            sub_t[base | l | s] += c;
            if (s == 0) break;
        }
        for (int s = l;; s = (s - 1) & l) { // subsets of l
            sup_t[base | s] += c;
            if (s == 0) break;
        }
    }
    void erase(int x) { insert(x, -1); }   // removes one copy of x (must be stored)

    ll count_sub(int q) const {   // returns #stored a with a & q == a
        int h = q >> lo_bits, l = q & lo_mask;
        ll r = 0;
        for (int s = h;; s = (s - 1) & h) {
            r += sub_t[(s << lo_bits) | l];
            if (s == 0) break;
        }
        return r;
    }
    ll count_super(int q) const {   // returns #stored a with a & q == q
        int h = q >> lo_bits, l = q & lo_mask, full = (1 << (B - lo_bits)) - 1;
        int comp = full ^ h;
        ll r = 0;
        for (int s = comp;; s = (s - 1) & comp) {
            r += sup_t[((h | s) << lo_bits) | l];
            if (s == 0) break;
        }
        return r;
    }
};
