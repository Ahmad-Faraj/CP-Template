// Example: Trie - AtCoder ABC287 E "Karuta" (https://atcoder.jp/contests/abc287/tasks/abc287_e)
// Task: for each word, the longest common prefix it shares with any other word.
// Uses: Trie<> t; t.insert(s); t.count_prefix(p) >= 2 (s and some other word start with p).
// Verified: CSES AC https://cses.fi/problemset/result/19528838/ (CSES1731 insertion/traversal adapter; erase and prefix counts checked locally)
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Trie.cpp"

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
    vector<string> s(n);
    Trie<> t;
    for (auto &it : s) {
        cin >> it;
        t.insert(it);
    }
    for (auto &it : s) {
        // binary search the longest prefix that at least two words share
        int lo = 0, hi = it.size();
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (t.count_prefix(it.substr(0, mid)) >= 2) lo = mid;
            else hi = mid - 1;
        }
        cout << lo << endl;
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
