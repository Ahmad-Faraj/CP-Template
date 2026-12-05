// Example: Aho_Corasick - Codeforces 963D "Frequency of String" (https://codeforces.com/problemset/problem/963/D)
// Task: for each distinct pattern m and k: shortest piece of s holding k occurrences of m, or -1.
// Uses: AhoCorasick ac(patterns); ac.search(s)[i] = patterns ending at i (|s| sqrt(sum) total).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/963/400956136
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Aho_Corasick.cpp"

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
    string s;
    int q;
    cin >> s >> q;
    vector<int> k(q);
    vector<string> m(q);
    for (int i = 0; i < q; i++) cin >> k[i] >> m[i];
    AhoCorasick ac(m);
    int n = s.size(), maxlen = 0;
    for (auto &it : m) maxlen = max(maxlen, (int)it.size());
    // up to 4.5e7 matches, 8 bytes each under #define int: search s in windows of B new
    // positions (plus maxlen - 1 chars of context) so only one window's lists live at once
    const int B = 1 << 14;
    vector<vector<int32_t>> occ(q); // occ[j] = end positions of pattern j
    for (int st = 0; st < n; st += B) {
        int from = max(0LL, st - maxlen + 1), to = min(n, st + B);
        auto res = ac.search(s.substr(from, to - from));
        for (int i = st; i < to; i++)
            for (auto j : res[i - from]) occ[j].push_back(i);
    }
    for (int i = 0; i < q; i++) {
        auto &o = occ[i];
        if ((int)o.size() < k[i]) {
            cout << -1 << endl;
            continue;
        }
        int best = LLONG_MAX;
        for (int j = 0; j + k[i] - 1 < (int)o.size(); j++)
            best = min(best, (int)o[j + k[i] - 1] - o[j]);
        cout << best + (int)m[i].size() << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
