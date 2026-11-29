// Example: Mod_Arithmetic - Codeforces 300C "Beautiful Numbers" (https://codeforces.com/problemset/problem/300/C)
// Task: count length-n numbers of digits a, b whose digit sum also uses only a, b (mod 1e9+7).
// Uses: mul_mod, add_mod, mod_inv (factorials and nCr mod 1e9+7).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/300/399193803
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../07_Math/Mod_Arithmetic.cpp"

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
    int a, b, n;
    cin >> a >> b >> n;
    vector<int> fact(n + 1), inv_fact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = mul_mod(fact[i - 1], i);
    inv_fact[n] = mod_inv(fact[n]);
    for (int i = n; i > 0; i--) inv_fact[i - 1] = mul_mod(inv_fact[i], i);
    auto good = [&](int s) {
        for (; s > 0; s /= 10)
            if (s % 10 != a && s % 10 != b) return false;
        return true;
    };
    int ans = 0;
    for (int i = 0; i <= n; i++) // i digits equal to a, n - i equal to b
        if (good(a * i + b * (n - i)))
            ans = add_mod(ans, mul_mod(fact[n], mul_mod(inv_fact[i], inv_fact[n - i])));
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
