// Hashing Updates Reverse: hash of any s[l..r] AND of its reverse while single characters change,
// so substring equality and "is s[l..r] a palindrome" work on a mutating string.
// Use when: "change s[i] to c" mixed with "is s[l..r] a palindrome" / "are s[a..b] and s[c..d]
//           equal" / "longest palindrome centred at i" (binary search on is_palindrome).
// Usage: Hashing_Updates_Reverse H(s);
//        H.update(i, c);              // s[i] = c
//        H.get_hash(l, r);            // hash of s[l..r]
//        H.rev_hash(l, r);            // hash of reverse(s[l..r]); comparable with get_hash
//        H.is_palindrome(l, r);  H.equal(l1, r1, l2, r2);
// Handles: any char values, l == r, update to the same char. Random base, mod 2^61 - 1.
// Time: build O(n) | update, get_hash, rev_hash, is_palindrome, equal O(log n)
// Indexing: 0-based, inclusive l <= r.
// Note: hashes are uint64_t: compare equal-length ranges only (equal() checks lengths).

#include <bits/stdc++.h>
using namespace std;

struct Hashing_Updates_Reverse {
    using u64 = uint64_t;
    static const u64 MD = (1ULL << 61) - 1;
    static u64 mul(u64 a, u64 b) {
        __uint128_t c = (__uint128_t)a * b;
        u64 r = (u64)(c & MD) + (u64)(c >> 61);
        return r >= MD ? r - MD : r;
    }
    static u64 add(u64 a, u64 b) { a += b; return a >= MD ? a - MD : a; }
    static u64 sub(u64 a, u64 b) { return a >= b ? a - b : a + MD - b; }
    static u64 power(u64 b, u64 e) {
        u64 r = 1;
        for (; e; e >>= 1, b = mul(b, b)) if (e & 1) r = mul(r, b);
        return r;
    }

    int n;
    string s;
    u64 B;
    vector<u64> pw, ipw, fw, rv; // fw: BIT of s[i] * B^i, rv: BIT of s[i] * B^(n-1-i)

    Hashing_Updates_Reverse(const string &str) : n((int)str.size()), s(str) {
        mt19937_64 rng((u64)chrono::steady_clock::now().time_since_epoch().count());
        B = rng() % (MD - 1000) + 500;
        pw.assign(n + 1, 1), ipw.assign(n + 1, 1);
        u64 iB = power(B, MD - 2);
        for (int i = 1; i <= n; i++) pw[i] = mul(pw[i - 1], B), ipw[i] = mul(ipw[i - 1], iB);
        fw.assign(n + 1, 0), rv.assign(n + 1, 0);
        for (int i = 0; i < n; i++) { // O(n) BIT build
            fw[i + 1] = add(fw[i + 1], mul(val(s[i]), pw[i]));
            rv[i + 1] = add(rv[i + 1], mul(val(s[i]), pw[n - 1 - i]));
            int j = (i + 1) + ((i + 1) & -(i + 1));
            if (j <= n) fw[j] = add(fw[j], fw[i + 1]), rv[j] = add(rv[j], rv[i + 1]);
        }
    }

    static u64 val(char c) { return (u64)(unsigned char)c + 1; }
    void bit_add(vector<u64> &t, int i, u64 v) {
        for (i++; i <= n; i += i & -i) t[i] = add(t[i], v);
    }
    u64 bit_sum(const vector<u64> &t, int i) { // sum over [0, i)
        u64 r = 0;
        for (; i > 0; i -= i & -i) r = add(r, t[i]);
        return r;
    }

    void update(int i, char c) {
        u64 o = val(s[i]), w = val(c);
        s[i] = c;
        bit_add(fw, i, mul(sub(w, o), pw[i]));
        bit_add(rv, i, mul(sub(w, o), pw[n - 1 - i]));
    }
    u64 get_hash(int l, int r) { // sum s[i] * B^(i - l)
        return mul(sub(bit_sum(fw, r + 1), bit_sum(fw, l)), ipw[l]);
    }
    u64 rev_hash(int l, int r) { // sum s[i] * B^(r - i) = hash of the reversed substring
        return mul(sub(bit_sum(rv, r + 1), bit_sum(rv, l)), ipw[n - 1 - r]);
    }
    bool is_palindrome(int l, int r) { return get_hash(l, r) == rev_hash(l, r); }
    bool equal(int l1, int r1, int l2, int r2) {
        return r1 - l1 == r2 - l2 && get_hash(l1, r1) == get_hash(l2, r2);
    }
};
