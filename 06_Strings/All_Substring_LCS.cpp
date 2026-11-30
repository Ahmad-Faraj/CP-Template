// Use when: LCS(a, b[i..j]) for every substring of b, n, m ~2000-5000 (O(n m) total).
// Usage: All_Substring_LCS A(a, b); A.query(i, j) O(j - i); A.table()[i][j] O(m^2) · 0-based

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
