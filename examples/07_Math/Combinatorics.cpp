// Example: Combinatorics - Library Checker "Binomial Coefficient (Prime Mod)" (https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod)
// Task: T queries: print C(n, k) mod a prime m, with n, k < min(m, 1e7).
// Uses: CountLib C(N, m); C.nCr(n, k).
// Verified: Library Checker binomial_coefficient_prime_mod official data, all 20 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Combinatorics.cpp"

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
    int T, m;
    cin >> T >> m;
    CountLib C(min(m - 1, (int)1e7), m); // tables up to N = largest n, all below m
    while (T--) {
        int n, k;
        cin >> n >> k;
        cout << C.nCr(n, k) << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
