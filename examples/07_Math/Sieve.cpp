// Example: Sieve - Library Checker "Enumerate Primes" (https://judge.yosupo.jp/problem/enumerate_primes)
// Task: print pi(N) and X, then every A-th prime starting at index B (p_B, p_{A+B}, ...), N <= 5e8.
// Uses: primes_up_to(n).
// Verified: Library Checker enumerate_primes official data, all 10 tests AC (local, 2x TL)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Sieve.cpp"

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
    int n, a, b;
    cin >> n >> a >> b;
    vector<int> p = primes_up_to(n);
    vector<int> out;
    for (int i = b; i < (int)p.size(); i += a) out.push_back(p[i]);
    cout << p.size() << ' ' << out.size() << endl;
    for (int i = 0; i < (int)out.size(); i++) cout << out[i] << " \n"[i + 1 == (int)out.size()];
    if (out.empty()) cout << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
