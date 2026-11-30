// Use when: max LCS over all rotations of s and t (circular strings), n, m ~2000-5000.
// Usage: int len = cyclic_lcs(s, t);   // strings or vectors
// Time: O(n m)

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
