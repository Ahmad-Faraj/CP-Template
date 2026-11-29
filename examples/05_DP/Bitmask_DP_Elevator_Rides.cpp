// Example: Bitmask_DP_Elevator_Rides - CSES 1653 "Elevator Rides" (https://cses.fi/problemset/task/1653)
// Task: n <= 20 people with weights w, elevator capacity x; minimum number of rides.
// Uses: elevator_rides(w, x).
// Verified: PENDING cses 1653
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../05_DP/Bitmask_DP_Elevator_Rides.cpp"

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
    int n, x;
    cin >> n >> x;
    vector<ll> w(n);
    for (auto &it : w) cin >> it;
    cout << elevator_rides(w, x) << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
