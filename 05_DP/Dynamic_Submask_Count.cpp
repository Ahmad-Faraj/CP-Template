// Dynamic Submask Count: multiset of B-bit masks with insert / erase, and online queries
//           "how many stored masks are submasks of q" / "how many are supermasks of q".
// Use when: add / remove numbers < 2^16..2^20 and ask "count a with a & q == a" (or a | q == a)
//           between updates, so a static SOS pass would have to be redone each time.
// Usage: Dynamic_Submask_Count d(B);  d.insert(x);  d.erase(x);  // erase one copy (x must exist)
//        d.count_sub(q);   // #stored a with (a & q) == a
//        d.count_super(q); // #stored a with (a & q) == q
//        d.insert(x, c);   // add c copies (c may be negative)
// Handles: duplicates, x = 0, q = 0, q = 2^B - 1, B odd.
// Time: every operation O(2^(B/2)) | memory 2 * 2^B long longs (B = 20: 16 MB)
// Indexing: masks in [0, 2^B)
// Note: B <= 22 or memory grows past 64 MB. Without erase/insert between queries, use SOS.cpp.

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

    void insert(int x, ll c = 1) {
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
    void erase(int x) { insert(x, -1); }

    ll count_sub(int q) const {
        int h = q >> lo_bits, l = q & lo_mask;
        ll r = 0;
        for (int s = h;; s = (s - 1) & h) {
            r += sub_t[(s << lo_bits) | l];
            if (s == 0) break;
        }
        return r;
    }
    ll count_super(int q) const {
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
