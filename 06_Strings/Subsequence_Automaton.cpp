// Use when:
//   - "is t a subsequence of s?" for many queries t
//   - "count distinct subsequences of s" (mod p), "shortest string that is NOT a subsequence"
//   - DP that walks s greedily: nxt[i][c] = first position >= i holding c
// Usage: Subsequence_Automaton A(s); A.is_subseq(t); A.count_distinct(mod); A.shortest_missing();
// Note: 0-based, lowercase 'a'..'z' (EDIT A0 / SIGMA). nxt[i][c] == n means "no such c".

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Subsequence_Automaton {
    static const int SIGMA = 26;
    static const char A0 = 'a';
    int n;
    string s;
    vector<array<int, SIGMA>> nxt; // size n + 1

    Subsequence_Automaton(const string &s) : n(s.size()), s(s), nxt(s.size() + 1) {
        nxt[n].fill(n);
        for (int i = n - 1; i >= 0; i--) nxt[i] = nxt[i + 1], nxt[i][s[i] - A0] = i;
    }
    bool is_subseq(const string &t) const {
        int p = 0;
        for (char ch : t) {
            if (p > n || nxt[p][ch - A0] == n) return false;
            p = nxt[p][ch - A0] + 1;
        }
        return true;
    }
    ll count_distinct(ll mod, bool with_empty = false) const { // distinct non-empty subsequences
        vector<ll> dp(n + 1); // dp[i] = distinct subsequences of s[0..i) incl. empty
        vector<int> last(SIGMA, -1);
        dp[0] = 1;
        for (int i = 0; i < n; i++) {
            int c = s[i] - A0;
            dp[i + 1] = 2 * dp[i] % mod;
            if (last[c] >= 0) dp[i + 1] = (dp[i + 1] - dp[last[c]] + mod) % mod;
            last[c] = i;
        }
        return (dp[n] - (with_empty ? 0 : 1) + mod) % mod;
    }
    string shortest_missing() const { // shortest (then lexicographically smallest) non-subsequence
        vector<int> len(n + 2, 0); // len[i] = answer length for suffix s[i..)
        vector<int> pick(n + 1, 0);
        len[n + 1] = 0;
        for (int i = n; i >= 0; i--) {
            len[i] = INT_MAX;
            for (int c = 0; c < SIGMA; c++) {
                int j = nxt[i][c];
                int l = j == n ? 1 : len[j + 1] + 1;
                if (l < len[i]) len[i] = l, pick[i] = c;
            }
        }
        string r;
        for (int i = 0;;) {
            int c = pick[i], j = nxt[i][c];
            r += char(A0 + c);
            if (j == n) break;
            i = j + 1;
        }
        return r;
    }
};
