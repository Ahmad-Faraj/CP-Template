// Example: Hashing_Dynamic - Codeforces 1200E "Compress Words" (https://codeforces.com/problemset/problem/1200/E)
// Task: merge words left to right, dropping the longest prefix of the next word that is a suffix.
// Uses: Dynamic_Hashing push_front / push_back, get_Hash() (suffix grows left, prefix grows right).
// Verified: Codeforces AC https://codeforces.com/problemset/submission/1200/400953381
// C-string regression cases: tests/06_Strings/Hashing_Dynamic.cpp
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define all(x) (x).begin(), (x).end()

#include "../../06_Strings/Hashing_Dynamic.cpp"

void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}

// the template takes 'a'..'z' only: each of the 62 input chars becomes a fixed 2-letter code
int code(char c) {
    if (isdigit(c)) return c - '0';
    if (isupper(c)) return 10 + c - 'A';
    return 36 + c - 'a';
}

void solve() {
    int n;
    cin >> n;
    string res;
    cin >> res;
    for (int i = 1; i < n; i++) {
        string w;
        cin >> w;
        int L = min(res.size(), w.size()), best = 0;
        Dynamic_Hashing suf(""), pre(""); // exercise the C-string constructor in the judge solution
        for (int k = 1; k <= L; k++) {
            int a = code(res[res.size() - k]), b = code(w[k - 1]);
            suf.push_front('a' + a % 26), suf.push_front('a' + a / 26);
            pre.push_back('a' + b / 26), pre.push_back('a' + b % 26);
            if (suf.get_Hash() == pre.get_Hash()) best = k;
        }
        res += w.substr(best);
    }
    cout << res << endl;
}

signed main() {
    fast_io();
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}
