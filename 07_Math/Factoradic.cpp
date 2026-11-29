// Factoradic: factorial number system for permutations of any size: permutation <-> digits,
// k-th permutation, adding ranks, p advanced by k steps, all in O(n log n) with a Fenwick tree.
// Use when: "the k-th permutation in lexicographic order" with n up to 2e5, "sum of two
//           permutations' ranks" (CF 501D), "the permutation k positions after p", "rank of a
//           permutation" for n <= 20.
// Usage: Factoradic f;
//        vector<int> d = f.perm_to_digits(p);     // d[i] = #unused values < p[i] (<= n-1-i)
//        vector<int> p = f.digits_to_perm(d);
//        vector<int> s = f.add_digits(a, b);      // (rank a + rank b) mod n!, as digits
//        vector<int> d = f.number_to_digits(k, n);  // k mod n!, any n
//        ll k = f.digits_to_number(d);            // n <= 20
//        f.kth_perm(n, k);  f.advance(p, k);  f.rank(p) (n <= 20);
// Handles: n = 0 and 1, k >= n! (taken mod n!), wrap-around past the last permutation.
// Time: perm <-> digits O(n log n) | add, number_to_digits O(n)
// Indexing: permutations of 0..n-1, 0-based ranks (rank 0 = 0 1 2 .. n-1)
// Note: digits_to_number / rank overflow ll for n > 20. For a 1..n permutation subtract 1 first.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Factoradic {
    vector<int> bit;
    int n_ = 0, lg = 0;
    void init(int n) { // all values 0..n-1 present
        n_ = n, bit.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            bit[i]++;
            int j = i + (i & -i);
            if (j <= n) bit[j] += bit[i];
        }
        lg = 1;
        while ((1 << lg) <= n) lg++;
    }
    void erase(int v) { // value v (0-based)
        for (int i = v + 1; i <= n_; i += i & -i) bit[i]--;
    }
    int less_than(int v) { // present values < v
        int s = 0;
        for (int i = v; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    int kth_present(int k) { // 0-based k-th present value
        int pos = 0;
        for (int b = lg; b >= 0; b--) {
            int nx = pos + (1 << b);
            if (nx <= n_ && bit[nx] <= k) pos = nx, k -= bit[nx];
        }
        return pos;
    }

    vector<int> perm_to_digits(const vector<int> &p) {
        int n = (int)p.size();
        init(n);
        vector<int> d(n);
        for (int i = 0; i < n; i++) d[i] = less_than(p[i]), erase(p[i]);
        return d;
    }
    vector<int> digits_to_perm(const vector<int> &d) {
        int n = (int)d.size();
        init(n);
        vector<int> p(n);
        for (int i = 0; i < n; i++) p[i] = kth_present(d[i]), erase(p[i]);
        return p;
    }
    vector<int> add_digits(vector<int> a, const vector<int> &b) { // same length
        int n = (int)a.size();
        ll carry = 0;
        for (int i = n - 1; i >= 0; i--) {
            ll base = n - i, s = a[i] + b[i] + carry;
            a[i] = (int)(s % base), carry = s / base;
        }
        return a;
    }
    vector<int> number_to_digits(ll k, int n) {
        vector<int> d(n, 0);
        for (int i = n - 1; i >= 0 && k > 0; i--) {
            ll base = n - i;
            d[i] = (int)(k % base), k /= base;
        }
        return d;
    }
    ll digits_to_number(const vector<int> &d) {
        int n = (int)d.size();
        ll k = 0;
        for (int i = 0; i < n; i++) k = k * (n - i) + d[i];
        return k;
    }
    vector<int> kth_perm(int n, ll k) { return digits_to_perm(number_to_digits(k, n)); }
    vector<int> advance(const vector<int> &p, ll k) { // k-th permutation after p, wraps mod n!
        int n = (int)p.size();
        return digits_to_perm(add_digits(perm_to_digits(p), number_to_digits(k, n)));
    }
    ll rank(const vector<int> &p) { return digits_to_number(perm_to_digits(p)); }
};
