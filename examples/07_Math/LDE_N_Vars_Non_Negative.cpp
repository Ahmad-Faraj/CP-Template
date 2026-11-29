// Example: LDE_N_Vars_Non_Negative - Codeforces 986F "Oppa Funcan Style Remastered" (https://codeforces.com/problemset/problem/986/F)
// Task: can n be written as a sum of divisors > 1 of k (with repetition)? t queries (n, k).
// Uses: LDE t(prime factors of k); t.can(n) when k has 3+ distinct primes.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/986/399193648
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/LDE_N_Vars_Non_Negative.cpp"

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
    const int LIM = 31622777; // > sqrt(1e15)
    vector<bool> comp(LIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIM; i++) {
        if (comp[i]) continue;
        primes.push_back(i);
        for (int j = i * i; j <= LIM; j += i) comp[j] = true;
    }
    int q;
    cin >> q;
    vector<int> N(q), K(q);
    for (int i = 0; i < q; i++) cin >> N[i] >> K[i];
    map<int, vector<int>> byk; // queries grouped by k: one table per distinct k
    for (int i = 0; i < q; i++) byk[K[i]].push_back(i);
    vector<int> ans(q, 0);
    for (auto &[k, ids] : byk) {
        vector<int> pf;
        int r = k;
        for (auto p : primes) {
            if (p * p > r) break;
            if (r % p == 0) {
                pf.push_back(p);
                while (r % p == 0) r /= p;
            }
        }
        if (r > 1) pf.push_back(r);
        if (pf.empty()) continue; // k = 1: no cycle of length > 1
        if (pf.size() == 1) {
            for (auto i : ids) ans[i] = N[i] % pf[0] == 0;
        } else if (pf.size() == 2) {
            // n = p*x + q*y, x, y >= 0: take the least y with q*y = n (mod p)
            int p = pf[0], qq = pf[1];
            int iq = 1, base = qq % p, e = p - 2; // p prime: q^(p-2) mod p
            while (e > 0) {
                if (e & 1) iq = (__int128)iq * base % p;
                base = (__int128)base * base % p;
                e >>= 1;
            }
            for (auto i : ids) {
                int y = (__int128)(N[i] % p) * iq % p;
                ans[i] = (__int128)y * qq <= N[i];
            }
        } else {
            LDE t(pf);
            for (auto i : ids) ans[i] = t.can(N[i]);
        }
    }
    for (int i = 0; i < q; i++) cout << (ans[i] ? "YES" : "NO") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
