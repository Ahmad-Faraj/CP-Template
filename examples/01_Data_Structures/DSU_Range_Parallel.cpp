// Example: DSU_Range_Parallel - Codeforces 1332C "K-Complete Word" (https://codeforces.com/problemset/problem/1332/C)
// Task: fewest letter changes so s is a palindrome with period k (n divisible by k).
// Uses: d.unite(0, k, n - k) for the period, d.unite(i, n-1-i, 1) for the mirror; d.find; d.size.
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1332/399158660
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/DSU_Range_Parallel.cpp"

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
    int n, k;
    string s;
    cin >> n >> k >> s;
    DSU_Range_Parallel d(n);
    d.unite(0, k, n - k); // s[i] = s[i + k] for every i
    for (int i = 0; i < n - 1 - i; i++) d.unite(i, n - 1 - i, 1);
    vector<array<int, 26>> f(n); // f[root][c] = how many positions of the class hold letter c
    for (int i = 0; i < n; i++) f[d.find(i)][s[i] - 'a']++;
    int ans = 0;
    for (int i = 0; i < n; i++)
        if (d.find(i) == i) ans += d.size(i) - *max_element(all(f[i])); // keep the commonest
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
