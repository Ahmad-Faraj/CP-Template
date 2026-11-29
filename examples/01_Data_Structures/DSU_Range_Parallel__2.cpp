// Example: DSU_Range_Parallel - Library Checker "Range Parallel Unionfind" (https://judge.yosupo.jp/problem/range_parallel_unionfind)
// Task: add edges (a+i, b+i) for i < k; after each query print sum of x_i*x_j over connected i<j.
// Uses: DSU_Range_Parallel d(n); d.unite(a, b, k, f) with f(keep, gone) merging component sums.
// Verified: Library Checker range_parallel_unionfind official data, all 29 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/DSU_Range_Parallel.cpp"

const int MOD = 998244353;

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
    vector<int> sum(n); // sum[root] = sum of x over that component, mod MOD
    for (auto &it : sum) cin >> it;
    DSU_Range_Parallel d(n);
    int X = 0;
    auto merge = [&](int keep, int gone) { // runs once per real merge
        X = (X + sum[keep] * sum[gone]) % MOD;
        sum[keep] = (sum[keep] + sum[gone]) % MOD;
    };
    while (q--) {
        int k, a, b;
        cin >> k >> a >> b;
        d.unite(a, b, k, merge);
        cout << X << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
