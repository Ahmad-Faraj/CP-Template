// Classic DP: edit distance (Levenshtein, with the list of operations) and longest common
// subsequence (with one optimal subsequence), for strings or any vectors.
// Use when: "minimum insertions / deletions / replacements to turn a into b" (CSES 1639),
// "longest common subsequence" (AtCoder DP F), print the LCS or the edit script.
// Usage: int d = edit_distance(a, b);                    // O(m) memory
//        auto [d, ops] = edit_script(a, b);              // ops: {'I'|'D'|'R'|'M', i, j}
//        int len = lcs_length(a, b);                     // O(m) memory
//        string s = lcs(a, b);                           // one LCS (same type as a)
// Handles: empty strings, equal strings, vector<int> or string inputs.
// Time: O(n m) all | memory O(m) for *_length / edit_distance, O(n m) for edit_script / lcs
// Indexing: ops give 0-based positions in the ORIGINAL a (i) and b (j): 'D' delete a[i],
//           'I' insert b[j] before a[i], 'R' replace a[i] by b[j], 'M' a[i] == b[j] kept.
// Note: n * m cells: reconstruction stores (n+1)(m+1) ints, keep n * m <= ~2.5e7.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class S> int edit_distance(const S& a, const S& b) {
    int n = a.size(), m = b.size();
    vector<int> dp(m + 1);
    iota(dp.begin(), dp.end(), 0);
    for (int i = 1; i <= n; i++) {
        int diag = dp[0];
        dp[0] = i;
        for (int j = 1; j <= m; j++) {
            int up = dp[j];
            dp[j] = min({dp[j] + 1, dp[j - 1] + 1, diag + (a[i - 1] == b[j - 1] ? 0 : 1)});
            diag = up;
        }
    }
    return dp[m];
}

struct Edit_Op {
    char type;
    int i, j;
};

template <class S> pair<int, vector<Edit_Op>> edit_script(const S& a, const S& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = min({dp[i - 1][j] + 1, dp[i][j - 1] + 1,
                            dp[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1)});
    vector<Edit_Op> ops;
    int i = n, j = m;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && dp[i][j] == dp[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : 1)) {
            ops.push_back({a[i - 1] == b[j - 1] ? 'M' : 'R', i - 1, j - 1});
            i--, j--;
        } else if (i > 0 && dp[i][j] == dp[i - 1][j] + 1) {
            ops.push_back({'D', i - 1, j});
            i--;
        } else {
            ops.push_back({'I', i, j - 1});
            j--;
        }
    }
    reverse(ops.begin(), ops.end());
    return {dp[n][m], ops};
}

template <class S> int lcs_length(const S& a, const S& b) {
    int m = b.size();
    vector<int> dp(m + 1, 0);
    for (size_t i = 1; i <= a.size(); i++) {
        int diag = 0;
        for (int j = 1; j <= m; j++) {
            int up = dp[j];
            dp[j] = a[i - 1] == b[j - 1] ? diag + 1 : max(dp[j], dp[j - 1]);
            diag = up;
        }
    }
    return dp[m];
}

template <class S> S lcs(const S& a, const S& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1
                                            : max(dp[i - 1][j], dp[i][j - 1]);
    S res;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) res.push_back(a[i - 1]), i--, j--;
        else if (dp[i - 1][j] >= dp[i][j - 1]) i--;
        else j--;
    }
    reverse(res.begin(), res.end());
    return res;
}
