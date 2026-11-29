// Bit Tricks: closed forms over ranges of integers (bit counts, XOR / AND / OR of [L, R]), k-th
// permutation and permutation rank, next number with the same popcount.
// Use when: "how many numbers in [0, n] have bit k set", "total set bits from 1 to n",
//           "XOR / AND / OR of all numbers from L to R", "the k-th permutation in lexicographic
//           order", "position of this permutation", "next mask with the same number of ones".
// Usage: count_bit_k(n, k); count_ones_upto(n); xor_upto(n); xor_range(L, R);
//        and_range(L, R); or_range(L, R);
//        vector<int> p = kth_permutation(n, k);   ll r = perm_rank(p);   // p of 1..n, n <= 20
//        ll r = perm_rank_mod(p, MOD);           // any n, p a permutation of 1..n
//        ll y = next_same_popcount(x);
//        for (ll s = m; s; s = (s - 1) & m) {}   // every non-empty submask of m (EDIT inline)
// Handles: n = 0, L = R, L = 0, k-th / rank both 0-based (k = 0 is 1 2 .. n).
// Time: counts / range ops O(1) or O(log n) | kth_permutation, perm_rank O(n^2) |
//       perm_rank_mod O(n log n) | next_same_popcount O(1)
// Indexing: bits from 0 (least significant); permutations of 1..n
// Note: needs 0 <= L <= R, n >= 0, count_bit_k k <= 61. kth_permutation needs k < n!
//       (n <= 20 for long long). next_same_popcount(x) needs x > 0 and overflows past the top
//       bit (stop at 1 << N yourself).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// how many x in [0, n] have bit k set
ll count_bit_k(ll n, int k) {
    ll half = 1LL << k, cycle = half << 1;
    ll full = (n + 1) / cycle * half, rem = (n + 1) % cycle;
    return full + max(0LL, rem - half);
}

ll count_ones_upto(ll n) { // popcount(0) + popcount(1) + ... + popcount(n)
    ll s = 0;
    for (int k = 0; k < 62 && (1LL << k) <= n; k++) s += count_bit_k(n, k);
    return s;
}

ll xor_upto(ll n) { // 0 ^ 1 ^ ... ^ n
    ll r = n % 4;
    return r == 0 ? n : r == 1 ? 1 : r == 2 ? n + 1 : 0;
}

ll xor_range(ll L, ll R) { return xor_upto(R) ^ (L ? xor_upto(L - 1) : 0); }

ll and_range(ll L, ll R) { // common binary prefix of L and R
    while (R > L) R &= R - 1;
    return R;
}

ll or_range(ll L, ll R) {
    if (L == R) return L;
    int h = 63 - __builtin_clzll((unsigned long long)(L ^ R)); // highest differing bit
    return R | ((1LL << h) - 1);
}

vector<int> kth_permutation(int n, ll k) { // 0-based k in lexicographic order
    vector<ll> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
    vector<int> pool(n), res;
    iota(pool.begin(), pool.end(), 1);
    for (int i = n; i >= 1; i--) {
        ll idx = k / fact[i - 1];
        k %= fact[i - 1];
        res.push_back(pool[idx]);
        pool.erase(pool.begin() + idx);
    }
    return res;
}

ll perm_rank(const vector<int> &p) { // 0-based rank, n <= 20
    int n = p.size();
    ll r = 0, f = 1;
    for (int i = n - 1; i >= 0; i--) {
        ll smaller = 0;
        for (int j = i + 1; j < n; j++) smaller += p[j] < p[i];
        r += smaller * f;
        f *= n - i;
    }
    return r;
}

ll perm_rank_mod(const vector<int> &p, ll mod) { // p is a permutation of 1..n
    int n = p.size();
    vector<int> bit(n + 1, 0);
    ll r = 0, f = 1;
    for (int i = n - 1; i >= 0; i--) {
        ll smaller = 0;
        for (int x = p[i] - 1; x > 0; x -= x & -x) smaller += bit[x];
        for (int x = p[i]; x <= n; x += x & -x) bit[x]++;
        r = (r + smaller % mod * f) % mod;
        f = f * ((n - i) % mod) % mod;
    }
    return r;
}

ll next_same_popcount(ll x) { // Gosper's hack: next larger number with popcount(x) ones
    ll c = x & -x, r = x + c;
    return (((r ^ x) >> 2) / c) | r;
}
