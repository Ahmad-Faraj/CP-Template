// Example: Monotonic_Queue - CSES 3221 "Sliding Window Minimum" (https://cses.fi/problemset/task/3221)
// Task: generated array x_i = (a*x_{i-1} + b) mod c; XOR of the minimums of all k-windows.
// Uses: Monotonic_Queue<int> q; q.push(-x); q.pop(); -q.top() (max of negatives = min).
// Verified: CSES AC https://cses.fi/problemset/result/19526361/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../01_Data_Structures/Monotonic_Queue.cpp"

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
    int n, k, x, a, b, c;
    cin >> n >> k >> x >> a >> b >> c;
    Monotonic_Queue<int> q;
    int ans = 0;
    for (int i = 0; i < n; i++) {
        if (i) x = (a * x + b) % c;
        q.push(-x); // the queue keeps a max, so store negatives for a min
        if (i >= k) q.pop();
        if (i >= k - 1) ans ^= -q.top();
    }
    cout << ans << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
