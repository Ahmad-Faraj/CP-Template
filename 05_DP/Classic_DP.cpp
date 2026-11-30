// What: edit distance and longest common subsequence of two strings, plus the steps / one LCS.
// Use when:
//   - "min operations to turn a into b" (CSES 1639)
//   - longest common subsequence, print one (AtCoder DP F)
// Note: edit_script / lcs store (n+1)(m+1) ints: keep n m <= ~2.5e7 (else Hirschberg).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// returns min inserts / deletes / replaces to turn a into b, O(m) memory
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

// returns {distance, ops}; op {'I'|'D'|'R'|'M', i, j}, 0-based in the original a, b;
// 'I' inserts b[j] before a[i], 'M' = match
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

// returns the LCS length, O(m) memory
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

// returns one longest common subsequence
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
