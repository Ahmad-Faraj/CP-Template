// Sqrt Tree: O(1) range query for ANY associative operation (no idempotence or inverse needed),
//            with O(sqrt n) point update.
// Use when: many "[l, r]" queries (1e6..1e7) with an associative op such as + mod p, matrix or
//           affine-map product, gcd, min, string-hash concat, where O(log n) per query is too slow.
// Usage: auto op = [](ll a, ll b) { return a * b % MOD; };
//        Sqrt_Tree<ll, decltype(op)> st(a, op);
//        ll x = st.query(l, r);   st.update(i, v);
// Handles: n = 1, l == r, non-commutative ops (keeps left-to-right order).
// Time: build O(n log log n) | query O(1) | update O(sqrt n)
// Indexing: 0-based, ranges inclusive [l, r]
// Note: memory ~ n * (3 log log n + 3) values of T. T must be default-constructible.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T, class Op> struct Sqrt_Tree {
    Op op;
    int n, llg, index_sz;
    vector<T> v;
    vector<int> clz, layers, on_layer;
    vector<vector<T>> pref, suf, between;

    void build_block(int layer, int l, int r) {
        pref[layer][l] = v[l];
        for (int i = l + 1; i < r; i++) pref[layer][i] = op(pref[layer][i - 1], v[i]);
        suf[layer][r - 1] = v[r - 1];
        for (int i = r - 2; i >= l; i--) suf[layer][i] = op(v[i], suf[layer][i + 1]);
    }
    void build_between(int layer, int lb, int rb, int offs) {
        int bsz_log = (layers[layer] + 1) >> 1, bcnt_log = layers[layer] >> 1;
        int bsz = 1 << bsz_log, bcnt = (rb - lb + bsz - 1) >> bsz_log;
        for (int i = 0; i < bcnt; i++) {
            T ans{};
            for (int j = i; j < bcnt; j++) {
                T add = suf[layer][lb + (j << bsz_log)];
                ans = (i == j) ? add : op(ans, add);
                between[layer - 1][offs + lb + (i << bcnt_log) + j] = ans;
            }
        }
    }
    void build_between_zero() {
        int bsz_log = (llg + 1) >> 1;
        for (int i = 0; i < index_sz; i++) v[n + i] = suf[0][i << bsz_log];
        build(1, n, n + index_sz, (1 << llg) - n);
    }
    void update_between_zero(int bid) {
        int bsz_log = (llg + 1) >> 1;
        v[n + bid] = suf[0][bid << bsz_log];
        update(1, n, n + index_sz, (1 << llg) - n, n + bid);
    }
    void build(int layer, int lb, int rb, int offs) {
        if (layer >= (int)layers.size()) return;
        int bsz = 1 << ((layers[layer] + 1) >> 1);
        for (int l = lb; l < rb; l += bsz) {
            int r = min(l + bsz, rb);
            build_block(layer, l, r);
            build(layer + 1, l, r, offs);
        }
        if (layer == 0) build_between_zero();
        else build_between(layer, lb, rb, offs);
    }
    void update(int layer, int lb, int rb, int offs, int x) {
        if (layer >= (int)layers.size()) return;
        int bsz_log = (layers[layer] + 1) >> 1, bsz = 1 << bsz_log;
        int bid = (x - lb) >> bsz_log;
        int l = lb + (bid << bsz_log), r = min(l + bsz, rb);
        build_block(layer, l, r);
        if (layer == 0) update_between_zero(bid);
        else build_between(layer, lb, rb, offs);
        update(layer + 1, l, r, offs, x);
    }
    T query(int l, int r, int offs, int base) {
        if (l == r) return v[l];
        if (l + 1 == r) return op(v[l], v[r]);
        int layer = on_layer[clz[(l - base) ^ (r - base)]];
        int bsz_log = (layers[layer] + 1) >> 1, bcnt_log = layers[layer] >> 1;
        int lb = (((l - base) >> layers[layer]) << layers[layer]) + base;
        int lblock = ((l - lb) >> bsz_log) + 1, rblock = ((r - lb) >> bsz_log) - 1;
        T ans = suf[layer][l];
        if (lblock <= rblock) {
            T add = layer == 0 ? query(n + lblock, n + rblock, (1 << llg) - n, n)
                               : between[layer - 1][offs + lb + (lblock << bcnt_log) + rblock];
            ans = op(ans, add);
        }
        return op(ans, pref[layer][r]);
    }

  public:
    Sqrt_Tree(const vector<T> &a, Op f) : op(f), n((int)a.size()), llg(0), v(a) {
        assert(n > 0);
        while ((1 << llg) < n) llg++;
        clz.assign(1 << llg, 0), on_layer.assign(llg + 1, 0);
        for (int i = 1; i < (int)clz.size(); i++) clz[i] = clz[i >> 1] + 1;
        int t = llg;
        while (t > 1) on_layer[t] = (int)layers.size(), layers.push_back(t), t = (t + 1) >> 1;
        for (int i = llg - 1; i >= 0; i--) on_layer[i] = max(on_layer[i], on_layer[i + 1]);
        int between_layers = max<int>(0, (int)layers.size() - 1);
        int bsz_log = (llg + 1) >> 1, bsz = 1 << bsz_log;
        index_sz = (n + bsz - 1) >> bsz_log;
        v.resize(n + index_sz);
        pref.assign(layers.size(), vector<T>(n + index_sz));
        suf.assign(layers.size(), vector<T>(n + index_sz));
        between.assign(between_layers, vector<T>((1 << llg) + bsz));
        build(0, 0, n, 0);
    }

    T query(int l, int r) { return query(l, r, 0, 0); } // op(a[l], ..., a[r])
    void update(int i, const T &x) {
        v[i] = x;
        update(0, 0, n, 0, i);
    }
};
