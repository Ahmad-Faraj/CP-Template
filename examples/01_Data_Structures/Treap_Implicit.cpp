// Example: Treap_Implicit - Library Checker "Dynamic Sequence Range Affine Range Sum" (https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum)
// Task: a sequence mod 998244353 with insert, erase, range reverse, range a = b*a + c, range sum.
// Uses: Treap_Implicit<mint9> t(a); insert(i, x); erase(i); reverse, update(b, c), query on [l, r).
// Verified: Library Checker dynamic_sequence_range_affine_range_sum official data, all 33 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Mod_Int.cpp"
#include "../../01_Data_Structures/Treap_Implicit.cpp"

using mint9 = ModInt<998244353>; // Mod_Int.cpp already names ModInt<1e9+7> mint

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

void solve() {
    int n, q;
    cin >> n >> q;
    vector<mint9> a(n);
    for (auto &it : a) {
        int x;
        cin >> x;
        it = x;
    }
    Treap_Implicit<mint9> t(a);
    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int i, x;
            cin >> i >> x;
            t.insert(i, x);
        } else if (type == 1) {
            int i;
            cin >> i;
            t.erase(i);
        } else if (type == 2) {
            int l, r;
            cin >> l >> r;
            t.reverse(l, r);
        } else if (type == 3) {
            int l, r, b, c;
            cin >> l >> r >> b >> c;
            t.update(l, r, b, c);
        } else {
            int l, r;
            cin >> l >> r;
            cout << t.query(l, r).val << endl;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
