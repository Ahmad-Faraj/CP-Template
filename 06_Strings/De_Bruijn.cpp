// De Bruijn: shortest cyclic sequence over alphabet {0..k-1} containing every length-n word once.
// Use when: "shortest string containing every PIN / every binary string of length n", "crack the
// safe" (CSES 1692), Eulerian circuit on the de Bruijn graph, universal cycles.
// Usage: vector<int> c = de_bruijn(k, n);          // cyclic, size k^n, lexicographically smallest
//        string s = de_bruijn_string(k, n, "01");   // LINEAR: size k^n + n - 1, every word appears
//                                                    //   exactly once as a substring
// Handles: k = 1 (c = {0}), n = 1 (0..k-1), n = 0 (empty).
// Time: O(k^n)
// Indexing: symbols 0..k-1; alphabet[i] is the char for symbol i
// Note: k^n must fit in memory (~1e7). Recursion depth n.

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
