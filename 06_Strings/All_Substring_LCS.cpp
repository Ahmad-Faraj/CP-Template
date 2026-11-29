// All Substring LCS: LCS(a, b[i..j]) for EVERY substring b[i..j] of b, from one O(n m) DP.
// Use when: "LCS of a with each substring / window of b", "for all i <= j report LCS(a, b[i..j])",
//           many window LCS queries on the same a, b with n, m up to ~2000-5000.
// Usage: All_Substring_LCS A(a, b);
//        A.query(i, j);                        // LCS(a, b[i..j]) in O(j - i + 1)
//        auto T = A.table();                   // T[i][j] = LCS(a, b[i..j]) for all i <= j, O(m^2)
// Handles: empty a (all 0), any == comparable value type (string or vector<T>).
// Time: build O(n m), memory O(m) | query O(j - i) | table O(m^2) time and memory
// Indexing: 0-based, inclusive i <= j over b.

#include <bits/stdc++.h>
using namespace std;

struct All_Substring_LCS {
    int m;
    vector<int> h; // h[k] (1-based k): LCS(a, b[i..k]) - LCS(a, b[i..k-1]) = 1 iff i > h[k]

    template <class S> All_Substring_LCS(const S &a, const S &b) : m((int)b.size()) {
        int n = (int)a.size();
        vector<int> f(m + 1);
        for (int j = 0; j <= m; j++) f[j] = j;  // row 0
        for (int i = 1; i <= n; i++) {
            int g = 0;                           // g[i][0] = 0
            for (int j = 1; j <= m; j++) {
                int fu = f[j];                   // f[i-1][j]
                if (a[i - 1] == b[j - 1]) f[j] = g, g = fu;
                else f[j] = max(fu, g), g = min(g, fu);
            }
        }
        h = f;
    }

    int query(int i, int j) { // LCS(a, b[i..j]), 0-based inclusive
        int res = 0;
        for (int k = i + 1; k <= j + 1; k++) res += (i + 1 > h[k]);
        return res;
    }

    vector<vector<int>> table() { // T[i][j] for 0 <= i <= j < m (other entries 0)
        vector<vector<int>> T(m, vector<int>(m, 0));
        for (int i = 0; i < m; i++)
            for (int j = i, c = 0; j < m; j++) c += (i + 1 > h[j + 1]), T[i][j] = c;
        return T;
    }
};
