// Example: Deque_Trick - Codeforces 1077F1 "Pictures with Kittens (easy version)" (https://codeforces.com/problemset/problem/1077/F1)
// Task: repost exactly x of n pictures so every k in a row has a repost; max beauty sum, or -1.
// Uses: max_pick_every_k(a, k, x).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1077/399157370
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Deque_Trick.cpp"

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
    int n, k, x;
    cin >> n >> k >> x;
    vector<ll> a(n);
    for (auto &it : a) cin >> it;
    cout << max_pick_every_k(a, k, x) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
