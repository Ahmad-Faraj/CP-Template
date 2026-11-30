#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/De_Bruijn.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int k = 1; k <= 5; k++) for (int n = 0; n <= 6; n++) {
        long long tot = 1; for (int i = 0; i < n; i++) tot *= k;
        if (tot > 20000) continue;
        auto c = de_bruijn(k, n);
        if (n == 0) { CHECK(c.empty(), "n0"); CHECK(de_bruijn_string(k, n, "abcde").empty(), "n0s"); continue; }
        CHECK((long long)c.size() == tot, "size k=%lld n=%lld", k, n);
        set<vector<int>> seen;
        for (size_t i = 0; i < c.size(); i++) { vector<int> w; for (int j = 0; j < n; j++) w.push_back(c[(i + j) % c.size()]); seen.insert(w); }
        CHECK((long long)seen.size() == tot, "cyclic words k=%lld n=%lld", k, n);
        string alph = "abcde";
        string s = de_bruijn_string(k, n, alph);
        CHECK((long long)s.size() == tot + n - 1, "lin size k=%lld n=%lld got %zu", k, n, s.size());
        set<string> ws; for (size_t i = 0; i + n <= s.size(); i++) ws.insert(s.substr(i, n));
        CHECK((long long)ws.size() == tot, "lin words k=%lld n=%lld", k, n);
        // lexicographically smallest: brute over all cyclic sequences for tiny cases
        if (tot <= 9 && k <= 3) {
            vector<int> best; vector<int> cur(tot, 0);
            function<void(int)> rec = [&](int i) {
                if (i == (int)tot) {
                    set<vector<int>> sw; for (int a = 0; a < tot; a++) { vector<int> w; for (int j = 0; j < n; j++) w.push_back(cur[(a + j) % tot]); sw.insert(w); }
                    if ((long long)sw.size() == tot && (best.empty() || cur < best)) best = cur;
                    return;
                }
                for (int x = 0; x < k; x++) cur[i] = x, rec(i + 1);
            };
            rec(0);
            CHECK(best == c, "lexmin k=%lld n=%lld", k, n);
        }
        cases++;
    }
    printf("De_Bruijn OK %lld\n", cases);
}
