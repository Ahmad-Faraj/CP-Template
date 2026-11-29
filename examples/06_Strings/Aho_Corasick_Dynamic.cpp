// Example: Aho_Corasick_Dynamic - Codeforces 710F "String Set Queries" (https://codeforces.com/problemset/problem/710/F)
// Task: online: add a string, delete a string, count occurrences of all set strings in a text.
// Uses: aho_corasick insert(p), count(t); deletions go into a second automaton (ac - del).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/710/399162891
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Aho_Corasick_Dynamic.cpp"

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
    int m;
    cin >> m;
    aho_corasick ac, del; // answer = ac.count(t) - del.count(t)
    while (m--) {
        int type;
        string s;
        cin >> type >> s;
        if (type == 1) ac.insert(s);
        else if (type == 2) del.insert(s);
        else cout << ac.count(s) - del.count(s) << endl << flush; // online: flush each answer
    }
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
