// Example: Segment_Tree_Lazy_Generic - Library Checker "Range Affine Range Sum" (https://judge.yosupo.jp/problem/range_affine_range_sum)
// Task: on [l, r): "0 l r b c" a[i] = b * a[i] + c, "1 l r" print the sum mod 998244353.
// Uses: struct M { S, F, op, e, mapping, composition, id }, LazySeg<M> t(v), t.apply(l, r, f),
//       t.prod(l, r).
// Verified: Library Checker range_affine_range_sum official data, all 19 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/Segment_Tree_Lazy_Generic.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

const int MOD = 998244353;

struct M { // node = (sum, length), tag = x -> a * x + b
    struct S {
        int sum, len;
    };
    struct F {
        int a, b;
    };
    static S op(S x, S y) { return {(x.sum + y.sum) % MOD, x.len + y.len}; }
    static S e() { return {0, 0}; }
    static S mapping(F f, S x) { return {(f.a * x.sum + f.b * x.len) % MOD, x.len}; }
    static F composition(F f, F g) { return {f.a * g.a % MOD, (f.a * g.b + f.b) % MOD}; }
    static F id() { return {1, 0}; }
};

void solve() {
    int n, q;
    cin >> n >> q;
    vector<M::S> v(n);
    for (auto &it : v) cin >> it.sum, it.len = 1;
    LazySeg<M> t(v);
    while (q--) {
        int type, l, r;
        cin >> type >> l >> r;
        if (type == 0) {
            int b, c;
            cin >> b >> c;
            t.apply(l, r, M::F{b, c});
        } else
            cout << t.prod(l, r).sum << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
