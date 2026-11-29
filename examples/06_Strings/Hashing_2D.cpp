// Example: Hashing_2D - UVa 11019 "Matrix Matcher" (https://onlinejudge.org/external/110/11019.pdf)
// Task: count the positions where an X x Y pattern grid occurs inside an N x M text grid.
// Uses: Hash_2D G(grid), P(pattern); P.get_hash() vs G.get_hash(x1, y1, x2, y2) (ll hashes).
// Verified: PENDING uva 11019
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Hashing_2D.cpp"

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
    int n, m, x, y;
    cin >> n >> m;
    vector<string> g(n);
    for (auto &it : g) cin >> it;
    cin >> x >> y;
    vector<string> p(x);
    for (auto &it : p) cin >> it;
    int cnt = 0;
    if (x <= n && y <= m) {
        Hash_2D G(g), P(p);
        ll hp = P.get_hash();
        for (int i = 1; i + x - 1 <= n; i++)
            for (int j = 1; j + y - 1 <= m; j++)
                cnt += G.get_hash(i, j, i + x - 1, j + y - 1) == hp;
    }
    cout << cnt << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
