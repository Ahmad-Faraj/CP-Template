// Cyclic LCS: longest common subsequence of two strings when they may be rotated freely, i.e.
// max over all cyclic shifts s' of s (and t' of t) of LCS(s', t'), in O(n m).
// Use when: "circular / necklace strings", "LCS of two cyclic sequences", "rotate one string to
//           maximise the LCS", n, m up to ~2000-5000 (the naive n * LCS is O(n^2 m)).
// Usage: int len = cyclic_lcs(s, t);              // strings
//        int len = cyclic_lcs(vector<T> a, b);     // any == comparable values
// Handles: empty inputs (0), n = 1, repeated values. Rotating only s already covers rotating both.
// Time: O(n m) | memory (2n + 1)(m + 1) bytes
// Indexing: none (returns a length)

#include <bits/stdc++.h>
using namespace std;

template <class S> int cyclic_lcs(const S &s, const S &t) {
    int n = (int)s.size(), m = (int)t.size();
    if (!n || !m) return 0;
    // from: 0 = left, 1 = diagonal, 2 = up; dp only needed in the last column
    vector<vector<char>> from(2 * n + 1, vector<char>(m + 1, 0));
    vector<int> col(2 * n + 1), prv(m + 1, 0), cur(m + 1, 0);
    for (int i = 0; i <= 2 * n; i++) {
        for (int j = 0; j <= m; j++) {
            cur[j] = 0;
            if (j && cur[j - 1] > cur[j]) cur[j] = cur[j - 1], from[i][j] = 0;
            if (i && j && s[(i - 1) % n] == t[j - 1] && prv[j - 1] + 1 > cur[j])
                cur[j] = prv[j - 1] + 1, from[i][j] = 1;
            if (i && prv[j] > cur[j]) cur[j] = prv[j], from[i][j] = 2;
        }
        col[i] = cur[m];
        swap(prv, cur);
    }
    int ret = 0;
    for (int i = 0; i < n; i++) {
        ret = max(ret, col[i + n]);
        // re-root: drop row i so that the table starts at row i + 1
        int x = i + 1, y = 0;
        while (y <= m && from[x][y] == 0) y++;
        for (; y <= m && x <= 2 * n; x++) {
            from[x][y] = 0, col[x]--;
            if (x == 2 * n) break;
            for (; y <= m; y++) {
                if (from[x + 1][y] == 2) break;
                if (y + 1 <= m && from[x + 1][y + 1] == 1) { y++; break; }
            }
        }
    }
    return ret;
}
