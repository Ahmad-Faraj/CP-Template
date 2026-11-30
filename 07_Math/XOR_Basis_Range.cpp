// Use when:
//   - queries (l, r): max XOR of any subset of a[l..r] (CF 1100F): sort queries by r, add a[i]
//     in order, answer each query whose r = i
//   - "can x be made as a XOR of some of a[l..r]"
// Usage: b.add(a[i], i) for i = 0..r in order, then b.max_xor_from(l), b.can_make_from(x, l)
// Note: values < 2^BITS (2^62).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename T = ll, int BITS = 62> struct XOR_Basis_Range {
    array<T, BITS> basis{};
    array<int, BITS> newest{};
    ll count = 0;

    XOR_Basis_Range() {
        basis.fill(0);
        newest.fill(-1);
    }

    // add a[pos]; positions must arrive in increasing order
    void add(T x, int pos) {
        count++;
        for (int i = BITS - 1; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (newest[i] < pos) {
                swap(basis[i], x);
                swap(newest[i], pos);
            }
            if (!basis[i]) {
                basis[i] = x;
                newest[i] = pos;
                return;
            }
            x ^= basis[i];
            if (!x) return;
        }
    }

    int rank_from(int l) const { // how many basis vectors are usable for the suffix starting at l
        int total = 0;
        for (int i = 0; i < BITS; i++)
            if (basis[i] && newest[i] >= l) total++;
        return total;
    }

    T max_xor_from(int l) const { // largest subset XOR of a[l..last added]
        T res = 0;
        for (int i = BITS - 1; i >= 0; i--)
            if (basis[i] && newest[i] >= l && (res ^ basis[i]) > res) res ^= basis[i];
        return res;
    }

    bool can_make_from(T x, int l) const { // true if some subset of a[l..] XORs to x
        for (int i = BITS - 1; i >= 0; i--)
            if (((x >> i) & 1) && basis[i] && newest[i] >= l) x ^= basis[i];
        return x == 0;
    }

    // number of distinct subset XORs of a[l..] (0 included)
    ll distinct_count_from(int l) const { return 1LL << rank_from(l); }
};
