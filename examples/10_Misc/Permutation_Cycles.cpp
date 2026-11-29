// Example: Permutation_Cycles - Codeforces 1327D "Infinite Path" (https://codeforces.com/problemset/problem/1327/D)
// Task: smallest k >= 1 such that p^k has a cycle whose positions all share one color.
// Uses: decompose(p); p^d splits a cycle of length len (d | len) into d cycles s, s + d, ...
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1327/399158313
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../10_Misc/Permutation_Cycles.cpp"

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
    int n;
    cin >> n;
    vector<int> p(n), c(n);
    for (auto &it : p) cin >> it, it--;
    for (auto &it : c) cin >> it;
    int best = n;
    for (auto &cyc : decompose(p)) {
        int len = cyc.size();
        for (int d = 1; d <= len && d < best; d++) {
            if (len % d) continue;
            bool found = false;
            for (int s = 0; s < d && !found; s++) {
                bool same = true;
                for (int j = s + d; j < len && same; j += d) same = c[cyc[j]] == c[cyc[s]];
                found = same;
            }
            if (found) best = min(best, d);
        }
    }
    cout << best << endl;
}

signed main() {
    fast_io();
    int t = 1;
    cin >> t;
    while (t--) solve();
    return 0;
}
