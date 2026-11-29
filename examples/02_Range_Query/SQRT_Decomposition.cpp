// Example: SQRT_Decomposition - CSES 1144 "Salary Queries" (https://cses.fi/problemset/task/1144)
// Task: salaries p; "! k x" sets p[k] = x, "? a b" counts employees with salary in [a, b].
// Uses: SqrtDecomp sd(cnt) over compressed salaries, sd.update(i, v), sd.query(l, r), sd.arr.
// Verified: CSES AC https://cses.fi/problemset/result/19399592/
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../02_Range_Query/SQRT_Decomposition.cpp"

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
    int n, q;
    cin >> n >> q;
    vector<int> p(n), vals;
    for (auto &it : p) cin >> it, vals.push_back(it);
    vector<char> tp(q);
    vector<int> A(q), B(q);
    for (int i = 0; i < q; i++) {
        cin >> tp[i] >> A[i] >> B[i];
        if (tp[i] == '!') vals.push_back(B[i]);
    }
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    auto id = [&](int v) { return lower_bound(all(vals), v) - vals.begin(); };
    vector<int> cnt(vals.size(), 0); // cnt[v] = employees earning vals[v]
    for (auto &it : p) cnt[id(it)]++;
    SqrtDecomp sd(cnt);
    for (int i = 0; i < q; i++) {
        if (tp[i] == '!') {
            int k = A[i] - 1, a = id(p[k]), b = id(B[i]);
            sd.update(a, sd.arr[a] - 1);
            sd.update(b, sd.arr[b] + 1);
            p[k] = B[i];
        } else {
            int l = lower_bound(all(vals), A[i]) - vals.begin();
            int r = upper_bound(all(vals), B[i]) - vals.begin() - 1;
            cout << sd.query(l, r) << endl;
        }
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
