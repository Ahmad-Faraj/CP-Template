// Example: Games_On_Graph - AtCoder ABC209 E "Shiritori" (https://atcoder.jp/contests/abc209/tasks/abc209_e)
// Task: a word may follow another if its first 3 letters are the other's last 3; for each word
//       said first, does Takahashi (moves second) win, Aoki win, or is it a draw?
// Uses: Games_On_Graph g(52^3), g.add_move(u, v), g.run(), g.winning / g.losing.
// Verified: AtCoder AC https://atcoder.jp/contests/abc209/submissions/80945801
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../08_Game_Theory/Games_On_Graph.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

int code3(const string &s) { // 3 letters (A-Z, a-z) -> 0 .. 52^3 - 1
    auto c = [](char ch) { return isupper(ch) ? ch - 'A' : ch - 'a' + 26; };
    return (c(s[0]) * 52 + c(s[1])) * 52 + c(s[2]);
}

void solve() {
    int n;
    cin >> n;
    vector<int> to(n);
    Games_On_Graph g(52 * 52 * 52); // node = a 3-letter suffix, word = edge first3 -> last3
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        int u = code3(s.substr(0, 3)), v = code3(s.substr(s.size() - 3));
        g.add_move(u, v);
        to[i] = v;
    }
    g.run();
    // after the first word Aoki is to move at to[i]
    for (auto &v : to) cout << (g.losing[v] ? "Takahashi" : g.winning[v] ? "Aoki" : "Draw") << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
