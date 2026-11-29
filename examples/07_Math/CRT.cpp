// Example: CRT - Codeforces 338D "GCD Table" (https://codeforces.com/problemset/problem/338/D)
// Task: is there a row i <= n and column j with gcd(i, j + l) = a[l] for every l < k?
// Uses: crt(rems, mods, ok) on j = -l (mod a[l]) with non-coprime moduli.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/338/399192988
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/CRT.cpp"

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
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(k);
    for (auto &it : a) cin >> it;
    int L = 1; // the row must be a multiple of lcm(a)
    for (auto it : a) {
        int g = __gcd(L, it);
        if ((__int128)(L / g) * it > n) {
            cout << "NO" << endl;
            return;
        }
        L = L / g * it;
    }
    vector<int> rems(k);
    for (int l = 0; l < k; l++) rems[l] = -l;
    bool ok;
    auto [r, M] = crt(rems, a, ok);
    if (!ok) {
        cout << "NO" << endl;
        return;
    }
    int j = r == 0 ? M : r;
    if (j + k - 1 > m) {
        cout << "NO" << endl;
        return;
    }
    for (int l = 0; l < k; l++)
        if (__gcd(L, j + l) != a[l]) {
            cout << "NO" << endl;
            return;
        }
    cout << "YES" << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
