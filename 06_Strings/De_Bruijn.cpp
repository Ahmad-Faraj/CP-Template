// Use when: shortest string containing every length-n word over k symbols (CSES 1692).
// Usage: de_bruijn(k, n) = cyclic, size k^n; de_bruijn_string(k, n, "01") = linear, k^n + n - 1
// Note: k^n must fit in memory (~1e7).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> de_bruijn(int k, int n) {
    vector<int> res;
    if (n <= 0) return res;
    if (k == 1) return {0};
    vector<int> a(k * n + 1, 0);
    auto db = [&](auto &&self, int t, int p) -> void {
        if (t > n) {
            if (n % p == 0)
                for (int i = 1; i <= p; i++) res.push_back(a[i]);
            return;
        }
        a[t] = a[t - p];
        self(self, t + 1, p);
        for (int j = a[t - p] + 1; j < k; j++) {
            a[t] = j;
            self(self, t + 1, t);
        }
    };
    db(db, 1, 1);
    return res;
}

string de_bruijn_string(int k, int n, const string &alphabet) {
    vector<int> c = de_bruijn(k, n);
    string s;
    for (int x : c) s += alphabet[x];
    for (int i = 0; i + 1 < n && !c.empty(); i++) s += alphabet[c[i % c.size()]];
    return s;
}
