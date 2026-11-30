// Use when:
//   - XOR / AND / OR of every number in [L, R] (L, R up to 1e18)
//   - total count of 1 bits written from 0 to n; how many x in [0, n] have bit k set
//   - "print the k-th permutation" / "at which position is this permutation in sorted order"
//   - next larger number with the same count of 1 bits (all masks with k ones in order)
//   - loop over all submasks of m: for (s = m; s; s = (s - 1) & m) (s = 0 not visited)
// Note: permutations of 1..n, k and rank 0-based.
// Note: kth_permutation / perm_rank need n <= 20; bigger n: perm_rank_mod(p, MOD).
//       next_same_popcount needs x > 0.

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

// returns L ^ (L+1) ^ ... ^ R
ll xor_range(ll L, ll R) { return xor_upto(R) ^ (L ? xor_upto(L - 1) : 0); }

ll and_range(ll L, ll R) { // common binary prefix of L and R
    while (R > L) R &= R - 1;
    return R;
}

ll or_range(ll L, ll R) { // L | (L+1) | ... | R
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
