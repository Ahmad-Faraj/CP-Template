// Use when:
//   - "print the k-th permutation of 0..n-1 in lexicographic order"
//   - "which permutation comes k steps after p" with n up to 2e5 and k up to 1e18
//   - sum of two permutations: rank(p) + rank(q) mod n! (CF 501D):
//     F.digits_to_perm(F.add_digits(F.perm_to_digits(p), F.perm_to_digits(q)))
// Note: permutations of 0..n-1, rank 0 = 0 1 .. n-1 (k 0-based); advance wraps mod n!. rank /
//       digits_to_number overflow for n > 20.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Factoradic {
    vector<int> bit;
    int n_ = 0, lg = 0;
    // init / erase / less_than / kth_present: Fenwick tree of unused values (internal)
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

    // perm_to_digits / digits_to_perm: p <-> its factorial-base digits (d[i] < n - i)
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
    vector<int> add_digits(vector<int> a, const vector<int> &b) { // a + b in factorial base, wraps
        int n = (int)a.size();
        ll carry = 0;
        for (int i = n - 1; i >= 0; i--) {
            ll base = n - i, s = a[i] + b[i] + carry;
            a[i] = (int)(s % base), carry = s / base;
        }
        return a;
    }
    // number_to_digits / digits_to_number: k <-> n factorial-base digits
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
    // k-th permutation of 0..n-1, k 0-based
    vector<int> kth_perm(int n, ll k) { return digits_to_perm(number_to_digits(k, n)); }
    vector<int> advance(const vector<int> &p, ll k) { // k-th permutation after p, wraps mod n!
        int n = (int)p.size();
        return digits_to_perm(add_digits(perm_to_digits(p), number_to_digits(k, n)));
    }
    // 0-based position of p in lexicographic order
    ll rank(const vector<int> &p) { return digits_to_number(perm_to_digits(p)); }
};
