// Use when: array of size 2^k, "swap / reverse every block of size 2^j" + point set + range sum
//           (CF 1401F); Segment_Tree_Value_Xor: "a[i] ^= x for i in [l, r]" + range sum (CF 242E).
// Usage: XOR_Segment_Tree t(k, a); xor_index(x) turns the array into a[i ^ x] · 0-based [l, r]
//        Segment_Tree_Value_Xor v(a, B);  // every value < 2^B

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct XOR_Segment_Tree {
    int k, N;
    ll mask = 0;  // view[i] = a[i ^ mask]
    vector<ll> t; // t[N + p] = a[p] (original order)

    XOR_Segment_Tree(int k) : k(k), N(1 << k), t(2 * N, 0) {}
    XOR_Segment_Tree(int k, const vector<ll> &a) : XOR_Segment_Tree(k) {
        for (int i = 0; i < N; i++) t[N + i] = a[i];
        for (int i = N - 1; i >= 1; i--) t[i] = t[2 * i] + t[2 * i + 1];
    }

    void xor_index(ll x) { mask ^= x; }
    void swap_blocks(int j) { mask ^= 1LL << j; }
    void reverse_blocks(int j) { mask ^= (1LL << j) - 1; }
    void set(ll i, ll v) {
        int p = (int)((i ^ mask) + N);
        for (t[p] = v, p >>= 1; p; p >>= 1) t[p] = t[2 * p] + t[2 * p + 1];
    }
    void add(ll i, ll v) { set(i, get(i) + v); }
    ll get(ll i) { return t[(i ^ mask) + N]; }
    ll sum(ll l, ll r) { return sum(l, r, 0); }
    ll sum(ll l, ll r, ll x) { // view[i ^ x] = a[i ^ x ^ mask]
        if (l > r) return 0;
        return qry(1, k, 0, l, r, x ^ mask);
    }

  private:
    // node covers view indices [lo, lo + 2^lvl); with xor m its left/right child swap on bit lvl-1
    ll qry(int node, int lvl, ll lo, ll l, ll r, ll m) {
        ll hi = lo + (1LL << lvl) - 1;
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return t[node];
        ll half = 1LL << (lvl - 1);
        int left = 2 * node, right = 2 * node + 1;
        if (m >> (lvl - 1) & 1) swap(left, right);
        return qry(left, lvl - 1, lo, l, r, m) + qry(right, lvl - 1, lo + half, l, r, m);
    }
};

struct Segment_Tree_Value_Xor {
    int n, B;
    vector<int> cnt; // cnt[node * B + b] = how many values in the node have bit b set
    vector<ll> lz;           // pending xor
    vector<int> len;

    Segment_Tree_Value_Xor(const vector<ll> &a, int B = 30)
        : n((int)a.size()), B(B), cnt((4 * n + 4) * B, 0), lz(4 * n + 4, 0),
          len(4 * n + 4, 0) {
        if (n) build(1, 0, n - 1, a);
    }

    void apply_xor(int l, int r, ll x) { if (l <= r) upd(1, 0, n - 1, l, r, x); }
    ll sum(int l, int r) {
        if (l > r) return 0;
        vector<ll> c(B, 0);
        qry(1, 0, n - 1, l, r, c);
        ll s = 0;
        for (int b = 0; b < B; b++) s += c[b] << b;
        return s;
    }
    ll get(int i) { return sum(i, i); }

  private:
    void pull(int x) {
        for (int b = 0; b < B; b++)
            cnt[x * B + b] = cnt[2 * x * B + b] + cnt[(2 * x + 1) * B + b];
    }
    void build(int x, int lo, int hi, const vector<ll> &a) {
        len[x] = hi - lo + 1;
        if (lo == hi) {
            for (int b = 0; b < B; b++) cnt[x * B + b] = a[lo] >> b & 1;
            return;
        }
        int m = (lo + hi) / 2;
        build(2 * x, lo, m, a), build(2 * x + 1, m + 1, hi, a);
        pull(x);
    }
    void apply(int x, ll v) {
        for (int b = 0; b < B; b++)
            if (v >> b & 1) cnt[x * B + b] = len[x] - cnt[x * B + b];
        lz[x] ^= v;
    }
    void push(int x) {
        if (lz[x]) apply(2 * x, lz[x]), apply(2 * x + 1, lz[x]), lz[x] = 0;
    }
    void upd(int x, int lo, int hi, int l, int r, ll v) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) { apply(x, v); return; }
        push(x);
        int m = (lo + hi) / 2;
        upd(2 * x, lo, m, l, r, v), upd(2 * x + 1, m + 1, hi, l, r, v);
        pull(x);
    }
    void qry(int x, int lo, int hi, int l, int r, vector<ll> &c) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) {
            for (int b = 0; b < B; b++) c[b] += cnt[x * B + b];
            return;
        }
        push(x);
        int m = (lo + hi) / 2;
        qry(2 * x, lo, m, l, r, c), qry(2 * x + 1, m + 1, hi, l, r, c);
    }
};
